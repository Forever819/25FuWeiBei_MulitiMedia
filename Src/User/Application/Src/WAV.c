// Encoding: UTF-8
#include "WAV.h"

#include "stdio.h"
#include "string.h"

#include "HAL_DAC.h"
#include "HAL_DMA.h"
#include "HAL_Timer.h"
#include "HAL_I2S.h"

#include "ES8388.h"
#include "myfatfs.h"
#include "SGMUX.h"
#include "PAM8403.h"
#include "LED.h"

#define DAC_DATA_SHIFT 8 // 控制DAC输出幅值 从而控制音量
#define DAC_BUFFER_SIZE 64
#define WAV_READ_BUFFER_SIZE (DAC_BUFFER_SIZE * 4)
#define WAV_Recorder_DIR_Path "0:/Record"

#define WAV_Write_BUFFER_SIZE 64

static FIL record_file;
static volatile WAV_DEC_MODE_e wav_dec_mode = WAV_DEC_HW;
static volatile WAV_STATUS_e wav_status = WAV_IDLE;
static volatile uint32_t wav_record_file_size = 0;
static volatile uint8_t wav_record_stop_flag = 0;

// WAV 软解码所需的缓冲区
static uint8_t wav_read_buffer[WAV_READ_BUFFER_SIZE]; // 从FATFS读取的WAV数据缓冲区(读取的是PCM数据，是int16,小端序)
static uint16_t wav_dac_buffer[DAC_BUFFER_SIZE];      // 处理后的DAC数据缓冲区(注意是uint16)
static uint16_t *DAC_DMA_Buffer0 = wav_dac_buffer;
static uint16_t *DAC_DMA_Buffer1 = wav_dac_buffer + DAC_BUFFER_SIZE / 2;
// WAV 硬解码所需的缓冲区 复用WAV_Read_Buffer 无需处理数据直接发送
static uint16_t *I2S_TX_DMA_Buffer0 = (uint16_t *)wav_read_buffer;
static uint16_t *I2S_TX_DMA_Buffer1 = (uint16_t *)(wav_read_buffer + WAV_READ_BUFFER_SIZE / 4);
// WAV 录音所需的缓冲区
static uint8_t wav_i2s_rxbuffer[WAV_Write_BUFFER_SIZE];
static uint16_t *I2S_RX_DMA_Buffer0 = (uint16_t *)wav_i2s_rxbuffer;
static uint16_t *I2S_RX_DMA_Buffer1 = (uint16_t *)(wav_i2s_rxbuffer + WAV_Write_BUFFER_SIZE / 2);

volatile uint8_t wav_buf0_need_fill = 0;
volatile uint8_t wav_buf1_need_fill = 0;
volatile uint8_t wav_record_en = 0;
volatile uint32_t record_time = 0;

static void WAV_DAC_Data_Process(uint8_t *pcm_data_buffer_p, uint16_t *dac_buffer_p,
                                 uint16_t dac_data_num, uint8_t is_stereo_wav)
{
    if (!is_stereo_wav)
    {
        for (int i = 0; i < dac_data_num; i++)
        {
            int16_t sample =
                pcm_data_buffer_p[2 * i] | (pcm_data_buffer_p[2 * i + 1] << 8);
            dac_buffer_p[i] =
                (sample + 32768) >> DAC_DATA_SHIFT; // 16bit有符号转12bit无符号
        }
    }
    else
    {
        // 若是双声道，则只取左声道数据
        for (int i = 0; i < dac_data_num; i++)
        {
            int16_t sample =
                pcm_data_buffer_p[4 * i] | (pcm_data_buffer_p[4 * i + 1] << 8);
            dac_buffer_p[i] = (sample + 32768) >> DAC_DATA_SHIFT;
        }
    }
}

/**
 * @brief 初始化WAV播放功能
 *
 * 根据不同的解码模式(WAV_DEC_SW或WAV_DEC_HW)初始化相应的音频硬件接口，
 * 包括功放、DAC、I2S等外设的配置，为WAV音频播放做准备。
 *
 * @param 无
 * @return 无
 */
static void WAV_Play_Init(void)
{
    /* 初始化信号多路选择器，根据选择切换进入功放的信号源 */
    SGMUX_Init();

    /* 初始化PAM8403功放芯片，播放时需要关闭MUTE功能 */
    //    PAM8403_Init();

    if (wav_dec_mode == WAV_DEC_SW)
    {
        HAL_DAC_Init();
        HAL_DAC_DMA_Init();

        BSTIM16_Init();

        SGMUX_DAC_OUTPUT();
    }
    else if (wav_dec_mode == WAV_DEC_HW)
    {
        ES8388_init();
        HAL_I2S_TX_Init();
        HAL_I2S_TX_DMA_Init();

        ES8388_adda_cfg(1, 0);
        ES8388_output_cfg(1, 0);
        ES8388_spkvol_set(1, 8);
        ES8388_spkvol_set(2, 8);
        ES8388_i2s_cfg(0, 3);
        SGMUX_ES8388_OUTPUT();
    }
    else
    {
        printf("error wav_dec_mode %d \r\n", wav_dec_mode);
    }

    HAL_DMA_set_music_req(dma_wav_req);

    memset(wav_read_buffer, 0x00, WAV_READ_BUFFER_SIZE);
    memset(wav_dac_buffer, 0x00, DAC_BUFFER_SIZE);
    FL_DMA_ClearFlag_TransferComplete(DMA, DAC_DMA_CH);
    FL_DMA_ClearFlag_TransferComplete(DMA, I2S_TX_DMA_CH);
}

static void WAV_Record_Init(void)
{

    ES8388_init();
    HAL_I2S_RX_Init();
    HAL_I2S_RX_DMA_Init();

    ES8388_adda_cfg(0, 1);    /* 开启ADC */
    ES8388_input_cfg(0);      /* 开启输入通道(通道1,MIC所在通道) */
    ES8388_mic_gain(8);       /* MIC增益设置为最大 */
    ES8388_alc_ctrl(3, 7, 7); /* 开启立体声ALC控制,以提高录音音量 */

    ES8388_i2s_cfg(0, 3); /* 飞利浦标准,x16位数据长度 */

    memset(wav_i2s_rxbuffer, 0x00, WAV_Write_BUFFER_SIZE);

    wav_record_file_size = 0;
}

void WAV_Play_Pause(void)
{
    if (wav_status == WAV_PLAYING)
    {
        FL_DMA_EnableChannelSuspend(DMA, DAC_DMA_CH);
        FL_DMA_EnableChannelSuspend(DMA, I2S_TX_DMA_CH);

        PMA8403_Mute(FL_ENABLE);
    }
}

void WAV_Record_Pause(void)
{
}

void WAV_Play_Resume(void)
{
    if (wav_status == WAV_PLAYING)
    {
        FL_DMA_DisableChannelSuspend(DMA, DAC_DMA_CH);
        FL_DMA_DisableChannelSuspend(DMA, I2S_TX_DMA_CH);

        PMA8403_Mute(FL_DISABLE);
    }
}

uint8_t WAV_SetDecMode(WAV_DEC_MODE_e mode)
{
    if (wav_status != WAV_PLAYING)
    {
        wav_dec_mode = mode;
        return 0;
    }
    else
    {
        return 1;
    }
}
void WAV_Record_Stop(void)
{
    wav_record_stop_flag = 1;
    wav_record_en = 0;
}

void WAV_Play_Stop(void)
{
    wav_status = WAV_IDLE;

    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_4);
    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_0);

    FL_I2S_Disable(SPI3);
    FL_DAC_Disable(DAC0);
    PMA8403_Mute(FL_ENABLE);
    LED0_Blink_Stop();
}

WAV_STATUS_e WAV_Get_Status(void)
{
    return wav_status;
}

uint8_t WAV_Play(const char *wav_path)
{
    if (wav_status == WAV_RECORDING)
    {
        // 当前正在录音,应该暂停录音
        //        WAV_Recorder_Pause();
    }
    FL_I2S_Disable(SPI3);
    FL_DAC_Disable(DAC0);
    PMA8403_Mute(FL_ENABLE);

    WAV_Play_Init();
    // 读取歌曲信息
    printf("Playing %s \n", wav_path);
    strcpy(g_current_wav_info.current_wav_path, wav_path);
    if (FF_Read_WAV_Info(g_current_wav_info.current_wav_path,
                         &g_current_wav_info.offset, &g_current_wav_info.duration,
                         &g_current_wav_info.sample_freq,
                         &g_current_wav_info.is_stereo_wav))
    {
        printf("Read WAV Info failed\r\n");
        return 1;
    }

    if (wav_dec_mode == WAV_DEC_SW)
    {
        if (HAL_BSTIM16_SetSampleFreq(g_current_wav_info.sample_freq))
            return 2;
        // 读取PCM数据
        if (g_current_wav_info.is_stereo_wav)
        {
            // 双声道：每个采样点4字节，读取完整数据
            FF_Read_WAV_PCM_Data(g_current_wav_info.current_wav_path, wav_read_buffer,
                                 g_current_wav_info.offset, WAV_READ_BUFFER_SIZE, 0,
                                 &g_current_wav_info.is_wav_end);
        }
        else
        {
            // 单声道
            FF_Read_WAV_PCM_Data(g_current_wav_info.current_wav_path, wav_read_buffer,
                                 g_current_wav_info.offset, WAV_READ_BUFFER_SIZE / 2, 0,
                                 &g_current_wav_info.is_wav_end);
        }
        WAV_DAC_Data_Process(wav_read_buffer, wav_dac_buffer, DAC_BUFFER_SIZE,
                             g_current_wav_info.is_stereo_wav);
        HAL_DAC_DMA_Start(DAC_DMA_Buffer0, DAC_DMA_Buffer1, DAC_BUFFER_SIZE / 2);
    }
    else if (wav_dec_mode == WAV_DEC_HW)
    {
        if (HAL_I2S_SetAudioFreq(g_current_wav_info.sample_freq))
            return 3;
        FF_Read_WAV_PCM_Data(g_current_wav_info.current_wav_path, wav_read_buffer,
                             g_current_wav_info.offset, WAV_READ_BUFFER_SIZE, 0,
                             &g_current_wav_info.is_wav_end);
        I2S_TX_DMA_Buffer0 = (uint16_t *)wav_read_buffer;
        I2S_TX_DMA_Buffer1 = (uint16_t *)wav_read_buffer + WAV_READ_BUFFER_SIZE / 4;
        HAL_I2S_TX_DMA_Start(I2S_TX_DMA_Buffer0, I2S_TX_DMA_Buffer1, WAV_READ_BUFFER_SIZE / 4);
    }

    PMA8403_Mute(FL_DISABLE);

    LED0_Blink_Start(10, 1000);

    wav_status = WAV_PLAYING;

    return 0;
}

void WAV_Handler(void)
{

    if (wav_record_en)
    {
        static uint32_t t0 = 0;
        if (!t0)
            t0 = HAL_GetTick();
        if (HAL_GetTick() - t0 > record_time)
        {
            WAV_Record_Stop();
            t0 = 0;
        }
    }
}

void WAV_Record(uint32_t time)
{
    wav_record_en = 1;
    record_time = time;
    WAV_Record_Start();
}

uint8_t WAV_Record_Start(void)
{
    FRESULT res;
    UINT bw;
    DIR dir;

    uint16_t file_num = 0;
    char newfilename[32] = {WAV_Recorder_DIR_Path};

    if (wav_status == WAV_PLAYING)
    {
        // 当前正在播放,应该暂停播放
        WAV_Play_Pause();
    }
    wav_status = WAV_RECORDING;
    WAV_Record_Init();

    res = f_opendir(&dir, WAV_Recorder_DIR_Path);
    if (res == FR_NO_PATH)
    {
        printf("Record Dir not exits! Creating...\r\n");
        f_mkdir(WAV_Recorder_DIR_Path);
    }
    f_closedir(&dir);

    // 获取现在录音文件数量
    FF_search_files(WAV_Recorder_DIR_Path, ".wav", &file_num);
    sprintf(newfilename, "%s/%d.wav", WAV_Recorder_DIR_Path, file_num);
    // 写WAV头文件
    res = f_open(&record_file, newfilename, FA_CREATE_ALWAYS | FA_WRITE);
    if (res != FR_OK)
    {
        printf("open file failed\r\n");
        return 1;
    }
    res = f_lseek(&record_file, 44); // WAV文件头为44字节，跳过
    if (res != FR_OK)
    {
        printf("lseek file failed\r\n");
        return 1;
    }
    wav_record_file_size = 0; // 重置文件大小
    wav_record_stop_flag = 0; // 重置录音结束标志位
    printf("Record start!\r\n");
    HAL_I2S_RX_DMA_Start(I2S_RX_DMA_Buffer0, I2S_RX_DMA_Buffer1, WAV_Write_BUFFER_SIZE / 4); // 启动I2S DMA接收
    LED1_Blink_Start(10, 1000);
    return 0;
}

void WAV_Play_Process_Loop(void)
{
    if (WAV_Get_Status() == WAV_PLAYING)
    {
        // 优先处理音频
        if (wav_buf0_need_fill)
        {

            fill_wav_buffer(0);
            wav_buf0_need_fill = 0;
        }
        if (wav_buf1_need_fill)
        {

            fill_wav_buffer(1);
            wav_buf1_need_fill = 0;
        }
    }
}

void WAV_I2S_TX_Callback(void)
{
    static uint8_t i = 0;
    if ((++i) % 2 == 0)
        wav_buf1_need_fill = 1; // 标记需要补充 Buffer1
    else
        wav_buf0_need_fill = 1; // 标记需要补充 Buffer0
}

void HAL_I2S_RX_Callback(void)
{
    static uint8_t i = 0;
    static uint32_t bw = 0;

    if ((++i) % 2 == 0) // 第一次i=1 i%2==1 buffer0 filled
    {
        // i%2==0
        f_write(&record_file, wav_i2s_rxbuffer + WAV_Write_BUFFER_SIZE / 2, WAV_Write_BUFFER_SIZE / 2, &bw);
    }
    else
    {
        // i%2==1
        f_write(&record_file, wav_i2s_rxbuffer, WAV_Write_BUFFER_SIZE / 2, &bw);
    }

    wav_record_file_size += bw;
    if (bw != WAV_Write_BUFFER_SIZE / 2)
    {
        printf("error\r\n");
    }
    if (wav_record_stop_flag) // 外部触发标志位后关闭录音
    {
        __disable_irq();
        WAVHeader wavhead;
        FL_I2S_Disable(SPI3);
        ES8388_adda_cfg(0, 0);

        FL_DMA_DisableChannel(DMA, I2S_RX_DMA_CH);
        FL_DMA_DisableIT_TransferComplete(DMA, I2S_RX_DMA_CH);
        FL_DMA_ClearFlag_TransferComplete(DMA, I2S_RX_DMA_CH);

        FL_IWDT_ReloadCounter(IWDT);

        f_lseek(&record_file, 0);
        FF_WAV_Header_Set(&wavhead, 44 + wav_record_file_size, 44100, wav_record_file_size);
        f_write(&record_file, &wavhead, sizeof(wavhead), &bw);
        f_sync(&record_file);
        f_close(&record_file);

        LED1_Blink_Stop();
        i = 0;
        __enable_irq();
        printf("WAV record end at size %.1f KB\r\n ", (44 + wav_record_file_size) / 1024.0f);
    }
}

void WAV_DAC_TX_Callback(void)
{
    static uint8_t i = 0;
    if ((++i) % 2 == 0)
        wav_buf1_need_fill = 1; // 标记需要补充 Buffer1
    else
        wav_buf0_need_fill = 1; // 标记需要补充 Buffer0
}

void fill_wav_buffer(uint8_t buf_id)
{
    if (buf_id == 1)
    {

        // 填充buffer1
        if (wav_dec_mode == WAV_DEC_SW)
        {
            if (g_current_wav_info.is_stereo_wav)
            {
                FF_Read_WAV_PCM_Data_ISR(wav_read_buffer + WAV_READ_BUFFER_SIZE / 2, WAV_READ_BUFFER_SIZE / 2,
                                         &g_current_wav_info.is_wav_end);
            }
            else
            {
                FF_Read_WAV_PCM_Data_ISR(wav_read_buffer + WAV_READ_BUFFER_SIZE / 2, WAV_READ_BUFFER_SIZE / 4,
                                         &g_current_wav_info.is_wav_end);
            }

            WAV_DAC_Data_Process(wav_read_buffer + WAV_READ_BUFFER_SIZE / 2, DAC_DMA_Buffer1,
                                 DAC_BUFFER_SIZE / 2, g_current_wav_info.is_stereo_wav);
        }
        else
        {
            FF_Read_WAV_PCM_Data_ISR(wav_read_buffer + WAV_READ_BUFFER_SIZE / 2, WAV_READ_BUFFER_SIZE / 2, &g_current_wav_info.is_wav_end);
        }
    }
    else
    {
        // 填充buffer0
        if (wav_dec_mode == WAV_DEC_SW)
        {
            if (g_current_wav_info.is_stereo_wav)
            {
                FF_Read_WAV_PCM_Data_ISR(wav_read_buffer, WAV_READ_BUFFER_SIZE / 2,
                                         &g_current_wav_info.is_wav_end);
            }
            else
            {
                FF_Read_WAV_PCM_Data_ISR(wav_read_buffer, WAV_READ_BUFFER_SIZE / 4,
                                         &g_current_wav_info.is_wav_end);
            }

            WAV_DAC_Data_Process(wav_read_buffer, DAC_DMA_Buffer0, DAC_BUFFER_SIZE / 2,
                                 g_current_wav_info.is_stereo_wav);
        }
        else
        {
            FF_Read_WAV_PCM_Data_ISR(wav_read_buffer, WAV_READ_BUFFER_SIZE / 2, &g_current_wav_info.is_wav_end);
        }
    }

    if (g_current_wav_info.is_wav_end)
    {
        printf("wav end\r\n");
        WAV_Play_Stop();
    }
}