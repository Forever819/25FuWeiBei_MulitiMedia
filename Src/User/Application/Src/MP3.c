// 改自github.com/vanbwodonk/STM32F4_USB_MP3

#include "MP3.h"
#include "string.h"
#include "stdio.h"

#include "myfatfs.h"
#include "HAL_DAC.h"
#include "HAL_DMA.h"
#include "HAL_Timer.h"
#include "HAL_I2S.h"

#include "ES8388.h"
#include "PAM8403.h"
#include "SGMUX.h"
#include "led.h"
#if 1
#define MIN_REMAIN 2048
#define DAC_DATA_SHIFT 10
#define PCM_BUFFER_SIZE (1152 * 2)
// #define PCM_BUFFER_SIZE (1152 * 2)

// 地址对齐
// 1.处理器访问速度更快
// 2.某些 CPU 不支持非对齐访问，可能会直接报错
__attribute__((aligned(4))) uint8_t mp3_buf[BUFF_SIZE];
__attribute__((aligned(4))) int16_t pcm_buf0[PCM_BUFFER_SIZE];
__attribute__((aligned(4))) int16_t pcm_buf1[PCM_BUFFER_SIZE];

static uint16_t *DAC_DMA_Buffer0 = (uint16_t *)pcm_buf0;
static uint16_t *DAC_DMA_Buffer1 = (uint16_t *)pcm_buf1;
// WAV 硬解码所需的缓冲区 复用WAV_Read_Buffer 无需处理数据直接发送
static uint16_t *I2S_TX_DMA_Buffer0 = (uint16_t *)pcm_buf0;
static uint16_t *I2S_TX_DMA_Buffer1 = (uint16_t *)pcm_buf1;
static volatile mp3_out_mode_e mp3_out_mode = MP3_I2S_Out;
static MP3_PlayContext_t mp3_ctx = {0};

uint8_t MP3_Set_Out_Mode(mp3_out_mode_e mode)
{
    if (mp3_ctx.state == MP3_STATE_IDLE)
    {
        mp3_out_mode = mode;
        return 0;
    }
    return 1;
}

static void MP3_Play_Init(void)
{
    /* 初始化信号多路选择器，根据选择切换进入功放的信号源 */
    SGMUX_Init();

    /* 初始化PAM8403功放芯片，播放时需要关闭MUTE功能 */
    //    PAM8403_Init();

    if (mp3_out_mode == MP3_DAC_Out)
    {
        HAL_DAC_Init();
        HAL_DAC_DMA_Init();
        BSTIM16_Init();

        SGMUX_DAC_OUTPUT();
    }
    else if (mp3_out_mode == MP3_I2S_Out)
    {
        ES8388_init();
        HAL_I2S_TX_Init();
        HAL_I2S_TX_DMA_Init();

        ES8388_adda_cfg(1, 0);
        ES8388_output_cfg(1, 1);
        ES8388_spkvol_set(1, 5);
        ES8388_spkvol_set(2, 5);
        ES8388_i2s_cfg(0, 3);
        SGMUX_ES8388_OUTPUT();
    }
    else
    {
        printf("error mp3_out_mode\r\n");
    }

    HAL_DMA_set_music_req(dma_mp3_req);

    memset(mp3_buf, 0x00, BUFF_SIZE);
    memset(pcm_buf0, 0x00, PCM_BUFFER_SIZE);
    memset(pcm_buf1, 0x00, PCM_BUFFER_SIZE);
    FL_DMA_ClearFlag_TransferComplete(DMA, DAC_DMA_CH);
    FL_DMA_ClearFlag_TransferComplete(DMA, I2S_TX_DMA_CH);
}

static void MP3_DAC_Data_Process(int16_t *pcm_data_buffer_p, uint16_t *dac_buffer_p,
                                 uint16_t pcm_samples, uint8_t channels)
{
    uint16_t output_samples = pcm_samples / channels; // 输出样本数

    for (int i = 0; i < output_samples; i++)
    {
        int32_t mono_sample;
        if (channels == 2)
        {
            // 立体声混合为单声道
            mono_sample = (pcm_data_buffer_p[i * 2] + pcm_data_buffer_p[i * 2 + 1]) / 2;
        }
        else
        {
            // 已经是单声道
            mono_sample = pcm_data_buffer_p[i];
        }

        uint16_t temp = (mono_sample + 32768) >> DAC_DATA_SHIFT;
        dac_buffer_p[i] = temp;
    }
}

void MP3_Play_Pause(void)
{
    if (mp3_ctx.state == MP3_STATE_PLAYING)
    {
        mp3_ctx.state = MP3_STATE_PAUSE;
        FL_DMA_EnableChannelSuspend(DMA, FL_DMA_CHANNEL_4);
        FL_DMA_EnableChannelSuspend(DMA, FL_DMA_CHANNEL_0);
        PMA8403_Mute(FL_ENABLE);
    }
}

void MP3_Play_Resume(void)
{
    if (mp3_ctx.state == MP3_STATE_PAUSE)
    {
        mp3_ctx.state = MP3_STATE_PLAYING;
        FL_DMA_DisableChannelSuspend(DMA, FL_DMA_CHANNEL_4);
        FL_DMA_DisableChannelSuspend(DMA, FL_DMA_CHANNEL_0);
        PMA8403_Mute(FL_DISABLE);
    }
}

void MP3_Stop(void)
{
    LED0_Blink_Stop();
    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_4);
    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_0);

    FL_I2S_Disable(SPI3);
    FL_DAC_Disable(DAC0);
    PMA8403_Mute(FL_ENABLE);
}

MP3_RESULT MP3_Handle_Decode_Error(int err)
{
    switch (err)
    {
    case ERR_MP3_INVALID_FRAMEHEADER: // -6
        printf("Invalid frame header, skipping 1 byte\r\n");
        mp3_ctx.phead++;
        mp3_ctx.buf_remain--;
        return MP3_NEED_SYNC;

    case ERR_MP3_INVALID_HUFFCODES: // -9
        printf("Invalid Huffman codes, skipping frame\r\n");
        mp3_ctx.phead++;
        mp3_ctx.buf_remain--;
        return MP3_NEED_SYNC;

    case ERR_MP3_INDATA_UNDERFLOW: // -1
        printf("Data underflow, need more data\r\n");
        return MP3_UNDERFLOW;

    case ERR_MP3_MAINDATA_UNDERFLOW: // -2
        printf("Main data underflow\r\n");
        mp3_ctx.phead++;
        mp3_ctx.buf_remain--;
        return MP3_NEED_SYNC;

    default:
        printf("Decode error: %d, skipping\r\n", err);
        mp3_ctx.phead++;
        mp3_ctx.buf_remain--;
        return MP3_NEED_SYNC;
    }
}

MP3_RESULT MP3_Process_One_Frame(void)
{
    int err;
    FRESULT fr;
    UINT br;
    // 寻找同步字
    mp3_ctx.offset = MP3FindSyncWord(mp3_ctx.phead, mp3_ctx.buf_remain);
    if (mp3_ctx.offset < 0)
    {
        // 移动剩余数据到缓冲区开头并读取更多数据
        if (mp3_ctx.buf_remain > 0)
        {
            memmove(mp3_buf, mp3_ctx.phead, mp3_ctx.buf_remain);
        }
        fr = f_read(mp3_ctx.f_mp3, mp3_buf + mp3_ctx.buf_remain, BUFF_SIZE - mp3_ctx.buf_remain, &br);
        if (fr == FR_OK && br > 0)
        {
            mp3_ctx.buf_remain += br;
            mp3_ctx.phead = mp3_buf;
            return MP3_NEED_SYNC;
        }
        else
        {
            printf("No sync word and no more data\r\n");
            return MP3_FINISHED;
        }
    }

    // 调整指针
    mp3_ctx.phead += mp3_ctx.offset;
    mp3_ctx.buf_remain -= mp3_ctx.offset;

    // 解码
    if (mp3_ctx.current_buffer == 1)
    {
        err = MP3Decode(mp3_ctx.mp3Decoder, &mp3_ctx.phead, &mp3_ctx.buf_remain, pcm_buf0, 0);
    }
    else
    {
        err = MP3Decode(mp3_ctx.mp3Decoder, &mp3_ctx.phead, &mp3_ctx.buf_remain, pcm_buf1, 0);
    }

    if (err)
    {
        return MP3_Handle_Decode_Error(err);
    }

    // 解码成功处理
    MP3GetLastFrameInfo(mp3_ctx.mp3Decoder, &mp3_ctx.mp3info);
    uint16_t output_samples = mp3_ctx.mp3info.outputSamps;
    mp3_ctx.total_pcm_bytes += output_samples * sizeof(int16_t);
    mp3_ctx.decode_count++;

    // // 处理PCM数据
    // MP3_Handle_PCM_Data(output_samples);

    return MP3_OK;
}

MP3_RESULT MP3_Skip_ID3Tag(FIL *f_mp3)
{
    FRESULT fr;
    UINT br;
    uint8_t header[10];
    fr = f_read(f_mp3, header, 10, &br);
    if (fr != FR_OK)
    {
        return MP3_FR_ERR;
    }

    if (memcmp(header, "ID3", 3) == 0)
    {
        // 计算ID3v2标签大小（同步安全整数）
        uint32_t id3_size = ((header[6] & 0x7F) << 21) |
                            ((header[7] & 0x7F) << 14) |
                            ((header[8] & 0x7F) << 7) |
                            (header[9] & 0x7F);
        fr = f_lseek(f_mp3, 10 + id3_size);
        if (fr != FR_OK)
        {
            return MP3_FR_ERR;
        }
        printf("Skipped ID3v2 tag: %d bytes\r\n", id3_size);
    }
    else
    {
        // 没有ID3标签，回到文件开头
        fr = f_lseek(f_mp3, 0);
        if (fr != FR_OK)
        {
            return MP3_FR_ERR;
        }
    }

    return MP3_OK;
}

MP3_RESULT MP3_Play_Start(FIL *f_mp3)
{
    if (mp3_ctx.state != MP3_STATE_IDLE)
    {
        MP3FreeDecoder(mp3_ctx.mp3Decoder);
        MP3_Stop();
        mp3_ctx.state = MP3_STATE_IDLE;
    }

    // 重置上下文
    memset(&mp3_ctx, 0, sizeof(mp3_ctx));
    mp3_ctx.f_mp3 = f_mp3;
    mp3_ctx.phead = mp3_buf;
    mp3_ctx.offset = 0;
    mp3_ctx.buf_remain = 0;
    mp3_ctx.state = MP3_STATE_INIT;
    return MP3_OK;
}

// 非阻塞处理函数，需要在主循环中周期性调用

MP3_RESULT MP3_Play_Process(void)
{
    FRESULT fr;
    UINT br;

    switch (mp3_ctx.state)
    {
    case MP3_STATE_IDLE:
        return MP3_OK;

    case MP3_STATE_INIT:
        // 跳过ID3标签
        if (MP3_Skip_ID3Tag(mp3_ctx.f_mp3) != MP3_OK)
        {
            mp3_ctx.state = MP3_STATE_ERROR;
            return MP3_FR_ERR;
        }

        MP3_Play_Init();
        mp3_ctx.mp3Decoder = MP3InitDecoder();
        if (!mp3_ctx.mp3Decoder)
        {
            mp3_ctx.state = MP3_STATE_ERROR;
            return MP3_DECODER_ERR;
        }

        // 读取初始数据
        fr = f_read(mp3_ctx.f_mp3, mp3_buf, BUFF_SIZE, &br);
        if (fr != FR_OK)
        {
            MP3FreeDecoder(mp3_ctx.mp3Decoder);
            mp3_ctx.state = MP3_STATE_ERROR;
            return MP3_FR_ERR;
        }
        mp3_ctx.buf_remain = br;
        mp3_ctx.prepare = 1;
        mp3_ctx.state = MP3_STATE_PREPARE;
        LED0_Blink_Start(10, 1000);
        break;

    case MP3_STATE_PREPARE:
        while (mp3_ctx.prepare > 0)
        {
            MP3_Process_One_Frame();

            mp3_ctx.current_buffer++; // 准备pcm_buffer0
            if (mp3_out_mode == MP3_DAC_Out)
                MP3_DAC_Data_Process(pcm_buf1, DAC_DMA_Buffer1, mp3_ctx.mp3info.outputSamps, mp3_ctx.mp3info.nChans); // 处理dac_buffer1
            if (mp3_ctx.prepare++ == 2)
            {
                printf("MP3 samplerate %d \r\n", mp3_ctx.mp3info.samprate);
                mp3_ctx.current_buffer = 0;
                mp3_ctx.prepare = -1;
                if (mp3_out_mode == MP3_DAC_Out)
                {
                    MP3_DAC_Data_Process(pcm_buf0, DAC_DMA_Buffer0, mp3_ctx.mp3info.outputSamps, mp3_ctx.mp3info.nChans); // 处理dac_buffer0
                    if (HAL_BSTIM16_SetSampleFreq(mp3_ctx.mp3info.samprate))
                        return MP3_SetFreq_ERR;
                    HAL_DAC_DMA_Start(DAC_DMA_Buffer0, DAC_DMA_Buffer1, mp3_ctx.mp3info.outputSamps / mp3_ctx.mp3info.nChans); // DAC只有一个声道outputsample 是L+R
                    SGMUX_DAC_OUTPUT();
                }
                else if (mp3_out_mode == MP3_I2S_Out)
                {
                    if (HAL_I2S_SetAudioFreq(mp3_ctx.mp3info.samprate))
                        return MP3_SetFreq_ERR;
                    HAL_I2S_TX_DMA_Start(I2S_TX_DMA_Buffer0, I2S_TX_DMA_Buffer1, mp3_ctx.mp3info.outputSamps);
                    SGMUX_ES8388_OUTPUT();
                }
                PMA8403_Mute(FL_DISABLE);
                mp3_ctx.state = MP3_STATE_PLAYING;
            }
        }
        break;
    case MP3_STATE_PLAYING:
        // 检查停止请求
        if (mp3_ctx.stop_requested)
        {
            mp3_ctx.state = MP3_STATE_STOPPING;
            break;
        }
        // 检查缓冲区准备状态（非阻塞）
        if (!mp3_ctx.buffer_ready)
        {
            return MP3_OK; // 等待缓冲区准备好，不阻塞
        }

        switch (MP3_Process_One_Frame())
        {
        case MP3_NEED_SYNC:
            MP3_Process_One_Frame();
            break;
        case MP3_FINISHED:
            mp3_ctx.state = MP3_STATE_STOPPING;
            break;

        default:
            break;
        }

        if (mp3_ctx.current_buffer == 1)
        {
            if (mp3_out_mode == MP3_DAC_Out)
                MP3_DAC_Data_Process(pcm_buf0, DAC_DMA_Buffer0, mp3_ctx.mp3info.outputSamps, mp3_ctx.mp3info.nChans);
        }
        else
        {
            if (mp3_out_mode == MP3_DAC_Out)
                MP3_DAC_Data_Process(pcm_buf1, DAC_DMA_Buffer1, mp3_ctx.mp3info.outputSamps, mp3_ctx.mp3info.nChans);
        }
        if (f_eof(mp3_ctx.f_mp3))
        {
            printf("Reached end of file\r\n");
            mp3_ctx.state = MP3_STATE_STOPPING;
            break;
        }
        if (mp3_ctx.buf_remain < MIN_REMAIN)
        {
            // 将剩余数据移到缓冲区开头
            memmove(mp3_buf, mp3_ctx.phead, mp3_ctx.buf_remain);

            // 读取新数据
            fr = f_read(mp3_ctx.f_mp3, mp3_buf + mp3_ctx.buf_remain, BUFF_SIZE - mp3_ctx.buf_remain, &br);
            if (fr == FR_OK && br > 0)
            {
                mp3_ctx.buf_remain += br;
                mp3_ctx.phead = mp3_buf;
            }
            else if (fr != FR_OK)
            {
                printf("File read error: %d\r\n", fr);
                MP3FreeDecoder(mp3_ctx.mp3Decoder);
                return MP3_FR_ERR;
            }
        }
        mp3_ctx.buffer_ready = 0;
        mp3_ctx.state = MP3_STATE_PLAYING;
        break;
    case MP3_STATE_PAUSE:
        return MP3_OK;
    case MP3_STATE_STOPPING:
        MP3FreeDecoder(mp3_ctx.mp3Decoder);
        MP3_Stop();
        mp3_ctx.state = MP3_STATE_IDLE;
        return MP3_FINISHED;

    case MP3_STATE_ERROR:
        MP3FreeDecoder(mp3_ctx.mp3Decoder);
        MP3_Stop();
        mp3_ctx.state = MP3_STATE_IDLE;
        return mp3_ctx.last_error;
    }

    return MP3_OK;
}

void MP3_I2S_TX_Callback()
{
    mp3_ctx.current_buffer = 1 - mp3_ctx.current_buffer; // 0<->1切换
    mp3_ctx.buffer_ready = 1;                            // 通知主线程
}

void MP3_DAC_TX_Callback()
{
    mp3_ctx.current_buffer = 1 - mp3_ctx.current_buffer; // 0<->1切换
    mp3_ctx.buffer_ready = 1;                            // 通知主线程
}

/*
 * Taken from
 * http://www.mikrocontroller.net/topic/252319
 */
static uint32_t Mp3ReadId3V2Text(FIL *pInFile, uint32_t unDataLen, char *pszBuffer, uint32_t unBufferSize)
{
    UINT unRead = 0;
    BYTE byEncoding = 0;
    if ((f_read(pInFile, &byEncoding, 1, &unRead) == FR_OK) && (unRead == 1))
    {
        unDataLen--;
        if (unDataLen <= (unBufferSize - 1))
        {
            if ((f_read(pInFile, pszBuffer, unDataLen, &unRead) == FR_OK) ||
                (unRead == unDataLen))
            {
                if (byEncoding == 0)
                {
                    // ISO-8859-1 multibyte
                    // just add a terminating zero
                    pszBuffer[unDataLen] = 0;
                }
                else if (byEncoding == 1)
                {
                    // UTF16LE unicode
                    uint32_t r = 0;
                    uint32_t w = 0;
                    if ((unDataLen > 2) && (pszBuffer[0] == 0xFF) && (pszBuffer[1] == 0xFE))
                    {
                        // ignore BOM, assume LE
                        r = 2;
                    }
                    for (; r < unDataLen; r += 2, w += 1)
                    {
                        // should be acceptable for 7 bit ascii
                        pszBuffer[w] = pszBuffer[r];
                    }
                    pszBuffer[w] = 0;
                }
            }
            else
            {
                return 1;
            }
        }
        else
        {
            // we won't read a partial text
            if (f_lseek(pInFile, f_tell(pInFile) + unDataLen) != FR_OK)
            {
                return 1;
            }
        }
    }
    else
    {
        return 1;
    }
    return 0;
}

/*
 * Taken from
 * http://www.mikrocontroller.net/topic/252319
 */
static uint32_t Mp3ReadId3V2Tag(FIL *pInFile, char *pszArtist, uint32_t unArtistSize, char *pszTitle, uint32_t unTitleSize)
{
    pszArtist[0] = 0;
    pszTitle[0] = 0;

    BYTE id3hd[10];
    UINT unRead = 0;
    if ((f_read(pInFile, id3hd, 10, &unRead) != FR_OK) || (unRead != 10))
    {
        return 1;
    }
    else
    {
        uint32_t unSkip = 0;
        if ((unRead == 10) &&
            (id3hd[0] == 'I') &&
            (id3hd[1] == 'D') &&
            (id3hd[2] == '3'))
        {
            unSkip += 10;
            unSkip = ((id3hd[6] & 0x7f) << 21) | ((id3hd[7] & 0x7f) << 14) | ((id3hd[8] & 0x7f) << 7) | (id3hd[9] & 0x7f);

            // try to get some information from the tag
            // skip the extended header, if present
            uint8_t unVersion = id3hd[3];
            if (id3hd[5] & 0x40)
            {
                BYTE exhd[4];
                f_read(pInFile, exhd, 4, &unRead);
                size_t unExHdrSkip = ((exhd[0] & 0x7f) << 21) | ((exhd[1] & 0x7f) << 14) | ((exhd[2] & 0x7f) << 7) | (exhd[3] & 0x7f);
                unExHdrSkip -= 4;
                if (f_lseek(pInFile, f_tell(pInFile) + unExHdrSkip) != FR_OK)
                {
                    return 1;
                }
            }
            uint32_t nFramesToRead = 2;
            while (nFramesToRead > 0)
            {
                char frhd[10];
                if ((f_read(pInFile, frhd, 10, &unRead) != FR_OK) || (unRead != 10))
                {
                    return 1;
                }
                if ((frhd[0] == 0) || (strncmp(frhd, "3DI", 3) == 0))
                {
                    break;
                }
                char szFrameId[5] = {0, 0, 0, 0, 0};
                memcpy(szFrameId, frhd, 4);
                uint32_t unFrameSize = 0;
                uint32_t i = 0;
                for (; i < 4; i++)
                {
                    if (unVersion == 3)
                    {
                        // ID3v2.3
                        unFrameSize <<= 8;
                        unFrameSize += frhd[i + 4];
                    }
                    if (unVersion == 4)
                    {
                        // ID3v2.4
                        unFrameSize <<= 7;
                        unFrameSize += frhd[i + 4] & 0x7F;
                    }
                }

                if (strcmp(szFrameId, "TPE1") == 0)
                {
                    // artist
                    if (Mp3ReadId3V2Text(pInFile, unFrameSize, pszArtist, unArtistSize) != 0)
                    {
                        break;
                    }
                    nFramesToRead--;
                }
                else if (strcmp(szFrameId, "TIT2") == 0)
                {
                    // title
                    if (Mp3ReadId3V2Text(pInFile, unFrameSize, pszTitle, unTitleSize) != 0)
                    {
                        break;
                    }
                    nFramesToRead--;
                }
                else
                {
                    if (f_lseek(pInFile, f_tell(pInFile) + unFrameSize) != FR_OK)
                    {
                        return 1;
                    }
                }
            }
        }
        if (f_lseek(pInFile, unSkip) != FR_OK)
        {
            return 1;
        }
    }

    return 0;
}
#else
MP3_RESULT MP3_Play_Start(FIL *f_mp3)
{
	return 0;
}
MP3_RESULT MP3_Play_Process(void)
{
	return 0;
}
void MP3_Play_Pause(void)
{
}
void MP3_Play_Resume(void)
{
}
uint8_t MP3_Set_Out_Mode(mp3_out_mode_e mode)
{
	return 0;
}
#endif
