/*
 * @Author: Kun
 * @Date: 2025-06-30 22:05:05
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-08-05 22:09:39
 * @FilePath: \MusicPlayerVer2.1\HAL\HAL_I2S.c
 * @Description
 *
 */
#include "HAL_I2S.h"

FL_I2S_InitTypeDef I2S_InitStruct = {0};

uint8_t HAL_I2S_SetAudioFreq(uint32_t freq)
{
    switch (freq)
    {
    case 192000:
        I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_192K;
        break;
    case 96000:
        I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_96K;
        break;
    case 48000:
        I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_48K;
        break;
    case 44100:
        I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_44K;
        break;
    default:
        printf("AudioFreq:%d is not supported\r\n", freq);
        return 1;
        break;
    }
    FL_I2S_Init(SPI3, &I2S_InitStruct);
    return 0;
}

void HAL_I2S_RX_Init(void)
{
	
		FL_I2S_DeInit(SPI3);

    // PC1 SSN/WS 声道选择
    FL_GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.pin = FL_GPIO_PIN_1;
    GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON4;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.pull = FL_GPIO_BOTH_DISABLE;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC2 SCK     串行时钟
    GPIO_InitStruct.pin = FL_GPIO_PIN_2;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON2;
    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC4 MOSI/SD ES8388 SDOUT
    GPIO_InitStruct.pin = FL_GPIO_PIN_4;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON2;
    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC11 MOSI/SD ES8388 SDIN
//    GPIO_InitStruct.pin = FL_GPIO_PIN_11;
//    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
//    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PE13 MCLK Master时钟输出 输出频率为256*Fs，其中Fs为音频采样频率
    GPIO_InitStruct.pin = FL_GPIO_PIN_13;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
    FL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    // I2S
    FL_I2S_DeInit(SPI3);
    I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_44K;
    I2S_InitStruct.clockPolarity = FL_I2S_IDLE_POLARITY_LOW;
    I2S_InitStruct.dataFormat = FL_I2S_DATAFORMAT_16B;
    I2S_InitStruct.mclkOutput = FL_ENABLE;
    I2S_InitStruct.mode = FL_I2S_MODE_MASTER_RX;
    I2S_InitStruct.standard = FL_I2S_STANDARD_PHILIPS;
    FL_I2S_Init(SPI3, &I2S_InitStruct);
}
void HAL_I2S_TX_Init(void)
{
	
		FL_I2S_DeInit(SPI3);

    // PC1 SSN/WS 声道选择
    FL_GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.pin = FL_GPIO_PIN_1;
    GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON4;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.pull = FL_GPIO_BOTH_DISABLE;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC2 SCK     串行时钟
    GPIO_InitStruct.pin = FL_GPIO_PIN_2;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON2;
    FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC4 MOSI/SD ES8388 SDOUT
    // GPIO_InitStruct.pin = FL_GPIO_PIN_4;
    // GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON2;
    // FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PC11 MOSI/SD ES8388 SDIN
   GPIO_InitStruct.pin = FL_GPIO_PIN_11;
   GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
   FL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    // PE13 MCLK Master时钟输出 输出频率为256*Fs，其中Fs为音频采样频率
    GPIO_InitStruct.pin = FL_GPIO_PIN_13;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
    FL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    // I2S
    I2S_InitStruct.audioFreq = FL_I2S_AUDIOFREQ_48K;
    I2S_InitStruct.clockPolarity = FL_I2S_IDLE_POLARITY_LOW;
    I2S_InitStruct.dataFormat = FL_I2S_DATAFORMAT_16B;
    I2S_InitStruct.mclkOutput = FL_ENABLE;
    I2S_InitStruct.mode = FL_I2S_MODE_MASTER_TX;
    I2S_InitStruct.standard = FL_I2S_STANDARD_PHILIPS;
    FL_I2S_Init(SPI3, &I2S_InitStruct);
}
