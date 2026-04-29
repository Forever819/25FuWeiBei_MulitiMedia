#include "fm33fk5xx_fl.h"

#define DAC_DMA_CH FL_DMA_CHANNEL_0
#define LCD_DMA_CH FL_DMA_CHANNEL_1
#define I2S_TX_DMA_CH FL_DMA_CHANNEL_4
#define I2S_RX_DMA_CH FL_DMA_CHANNEL_5

typedef enum
{
    dma_wav_req = 0,
    dma_mp3_req
}DMA_Req_e;
void HAL_DMA_set_music_req(DMA_Req_e req);

void xDMA_Gloabal_NVIC_Init(void);

void HAL_I2S_TX_DMA_Init(void);
void HAL_I2S_TX_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len);
void WAV_I2S_TX_Callback(void);
void MP3_I2S_TX_Callback(void);

void HAL_I2S_RX_DMA_Init(void);
void HAL_I2S_RX_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len);
void HAL_I2S_RX_Callback(void);

void HAL_DAC_DMA_Init(void);
void HAL_DAC_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len);
void WAV_DAC_TX_Callback(void);
void MP3_DAC_TX_Callback(void);

void SD_SPI_DMA_Init(void);

void LCD_SPI_DMA_Init(void);
void LCD_SPI_DMA_Config(uint16_t *buffer, uint32_t length);
void LCD_SPI_DMA_Transmit(uint16_t *buffer, uint32_t length);
