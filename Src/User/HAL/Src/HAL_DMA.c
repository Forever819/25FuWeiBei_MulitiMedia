#include "HAL_DMA.h"
#include "stdio.h"

// LCD Channel 1
// SD  Channel 2-tx 3-rx
// DAC Channel 0

// LCD SPI SPI0
// SD SPI SPI1



volatile static uint8_t g_sd_rx_complete_flag = 0;
volatile static uint8_t g_lcd_tx_complete_flag = 1;
volatile static DMA_Req_e g_current_dma_req = dma_wav_req; // 选择mp3或者wav的dma回调使能 0:MP3 1:WAV

__attribute__((weak)) void MP3_I2S_TX_Callback(void)
{}
__attribute__((weak)) void MP3_DAC_TX_Callback(void)
{}

void xDMA_Gloabal_NVIC_Init(void)
{
    FL_NVIC_ConfigTypeDef InterruptConfigStruct;
    InterruptConfigStruct.preemptPriority = 1U; // 配置DMA的优先级
    FL_NVIC_Init(&InterruptConfigStruct, DMA_IRQn);
}

void HAL_DMA_set_music_req(DMA_Req_e req)
{
    g_current_dma_req = req;
}

void DMA_IRQHandler(void)
{
    if (FL_DMA_IsActiveFlag_TransferComplete(DMA, DAC_DMA_CH))
    {
        // DAC
        FL_DMA_ClearFlag_TransferComplete(DMA, DAC_DMA_CH);
        if (g_current_dma_req == dma_wav_req)
            WAV_DAC_TX_Callback();
        else if(g_current_dma_req == dma_mp3_req)MP3_DAC_TX_Callback();
    }
    else if (FL_DMA_IsActiveFlag_TransferComplete(DMA, LCD_DMA_CH))
    {
        // LCD
        FL_DMA_ClearFlag_TransferComplete(DMA, LCD_DMA_CH);
        g_lcd_tx_complete_flag = 1;
    }
//    else if (FL_DMA_IsActiveFlag_TransferComplete(DMA, FL_DMA_CHANNEL_3))
//    {
//        // SD
//        FL_DMA_ClearFlag_TransferComplete(DMA, FL_DMA_CHANNEL_3);
//        // while(FL_SPI_IsActiveFlag_Busy(SPI1));
//        // FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_2);//关闭spi_tx_dma
//        // FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_3);//关闭spi_rx_dma
//    }
    else if (FL_DMA_IsActiveFlag_TransferComplete(DMA, I2S_TX_DMA_CH))
    {
        // I2S_TX
        FL_DMA_ClearFlag_TransferComplete(DMA, I2S_TX_DMA_CH);
        if (g_current_dma_req == dma_wav_req)
            WAV_I2S_TX_Callback();
        else if(g_current_dma_req == dma_mp3_req)MP3_I2S_TX_Callback();
    }
    else if (FL_DMA_IsActiveFlag_TransferComplete(DMA, I2S_RX_DMA_CH))
    {
        // I2S_RX
        FL_DMA_ClearFlag_TransferComplete(DMA, I2S_RX_DMA_CH);
        HAL_I2S_RX_Callback();
    }
		else
		{
				if (FL_DMA_IsActiveFlag_TransferHalfComplete(DMA, I2S_RX_DMA_CH))
				{
						printf("DMA Half Transfer\r\n");
						FL_DMA_ClearFlag_TransferHalfComplete(DMA, I2S_RX_DMA_CH);
				}
				else if (FL_DMA_IsActiveFlag_AddressError(DMA))
				{
						printf("DMA Transfer Error\r\n");
						FL_DMA_ClearFlag_AddressError(DMA);
				}
				else
				{
						printf("DMA IRQ Unknown Flag\r\n");
				}
		}
}

// I2S
void HAL_I2S_TX_DMA_Init(void)
{
    FL_DMA_InitTypeDef DMA_InitStruct;
    DMA_InitStruct.circMode = FL_ENABLE;
    DMA_InitStruct.dbufMode = FL_ENABLE;
    // DMA_InitStruct.dbufMode = FL_DISABLE;
    DMA_InitStruct.dataSize = FL_DMA_BANDWIDTH_16B;
    DMA_InitStruct.direction = FL_DMA_DIR_RAM_TO_PERIPHERAL;
    DMA_InitStruct.memoryAddressIncMode = FL_DMA_MEMORY_INC_MODE_INCREASE;
    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_SPI3_TX;
    DMA_InitStruct.peripheralAddressIncMode = FL_DMA_PERIPHERAL_INC_MODE_NOCHANGE;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_LOW;
	
		FL_DMA_Init(DMA, &DMA_InitStruct, I2S_TX_DMA_CH);
	
    FL_DMA_EnableIT_TransferComplete(DMA, I2S_TX_DMA_CH);
    
    xDMA_Gloabal_NVIC_Init();
}

void HAL_I2S_RX_DMA_Init(void)
{

    FL_DMA_InitTypeDef DMA_InitStruct;
    DMA_InitStruct.circMode = FL_ENABLE;
    DMA_InitStruct.dbufMode = FL_ENABLE;
    DMA_InitStruct.dataSize = FL_DMA_BANDWIDTH_16B;
    DMA_InitStruct.direction = FL_DMA_DIR_PERIPHERAL_TO_RAM;
    DMA_InitStruct.memoryAddressIncMode = FL_DMA_MEMORY_INC_MODE_INCREASE;
    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_SPI3_RX;
    DMA_InitStruct.peripheralAddressIncMode = FL_DMA_PERIPHERAL_INC_MODE_NOCHANGE;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_LOW;
	
		FL_DMA_Init(DMA, &DMA_InitStruct, I2S_RX_DMA_CH);
	
    FL_DMA_EnableIT_TransferComplete(DMA, I2S_RX_DMA_CH);
    

    xDMA_Gloabal_NVIC_Init();
}

void HAL_I2S_TX_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len)
{
    FL_DMA_ConfigTypeDef DMA_Config;
    DMA_Config.memoryAddress0 = (uint32_t)buf0;
    DMA_Config.memoryAddress1 = (uint32_t)buf1;
    /*!!!!*/ DMA_Config.peripheralAddress = (uint32_t)(&(SPI3->TXBUF));
    DMA_Config.transmissionCount = len - 1;
    FL_DMA_StartTransmission(DMA, &DMA_Config, I2S_TX_DMA_CH);
}

void HAL_I2S_RX_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len)
{
	
		FL_I2S_Disable(SPI3);
	
    FL_DMA_ConfigTypeDef DMA_Config;
    DMA_Config.memoryAddress0 = (uint32_t)buf0;
    DMA_Config.memoryAddress1 = (uint32_t)buf1;
    DMA_Config.peripheralAddress = (uint32_t)(&(SPI3->RXBUF));
    DMA_Config.transmissionCount = len - 1;
    FL_DMA_StartTransmission(DMA, &DMA_Config, I2S_RX_DMA_CH);
	
		FL_I2S_Enable(SPI3);
}

// DAC

void HAL_DAC_DMA_Init(void)
{
    FL_DMA_InitTypeDef DMA_InitStruct = {0};

    DMA_InitStruct.circMode = FL_ENABLE;
    DMA_InitStruct.dbufMode = FL_ENABLE;
    DMA_InitStruct.dataSize = FL_DMA_BANDWIDTH_16B;
    DMA_InitStruct.direction = FL_DMA_DIR_RAM_TO_PERIPHERAL;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_LOW;
    DMA_InitStruct.memoryAddressIncMode = FL_DMA_MEMORY_INC_MODE_INCREASE;
    DMA_InitStruct.peripheralAddressIncMode = FL_DMA_PERIPHERAL_INC_MODE_NOCHANGE;
    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_DAC0;

    FL_DMA_Init(DMA, &DMA_InitStruct, DAC_DMA_CH);

    FL_DMA_Enable(DMA);
    FL_DMA_EnableIT_TransferComplete(DMA, DAC_DMA_CH);

    xDMA_Gloabal_NVIC_Init();
}
void HAL_DAC_DMA_Start(uint16_t *buf0, uint16_t *buf1, uint32_t len)
{
    FL_DMA_ConfigTypeDef DMA_Config = {0};

    DMA_Config.peripheralAddress = (uint32_t)(&(DAC0->DHR));
    DMA_Config.memoryAddress0 = (uint32_t)buf0;
    DMA_Config.memoryAddress1 = (uint32_t)buf1;
    DMA_Config.transmissionCount = len - 1; // 配置DMA传输长度

    FL_DMA_StartTransmission(DMA, &DMA_Config, DAC_DMA_CH);

    FL_DMA_Enable(DMA);
    FL_BSTIM16_Enable(BSTIM16);
    FL_DAC_EnableDMAReq(DAC0);

    FL_DAC_Enable(DAC0);
}

// SD
void SD_SPI_DMA_Init(void)
{
    FL_NVIC_ConfigTypeDef InterruptConfigStruct;
    FL_DMA_InitTypeDef DMA_InitStruct = {0};
    DMA_InitStruct.circMode = FL_DISABLE;
    DMA_InitStruct.dbufMode = FL_DISABLE;
    DMA_InitStruct.dataSize = FL_DMA_BANDWIDTH_8B;
    DMA_InitStruct.memoryAddressIncMode = FL_DMA_MEMORY_INC_MODE_INCREASE;
    DMA_InitStruct.peripheralAddressIncMode = FL_DMA_PERIPHERAL_INC_MODE_NOCHANGE;

    DMA_InitStruct.direction = FL_DMA_DIR_RAM_TO_PERIPHERAL;
    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_SPI1_TX;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_LOW;
    (void)FL_DMA_Init(DMA, &DMA_InitStruct, FL_DMA_CHANNEL_2);

    DMA_InitStruct.direction = FL_DMA_DIR_PERIPHERAL_TO_RAM;
    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_SPI1_RX;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_LOW;
    (void)FL_DMA_Init(DMA, &DMA_InitStruct, FL_DMA_CHANNEL_3);

    FL_DMA_Enable(DMA);
    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_2);
    FL_DMA_DisableChannel(DMA, FL_DMA_CHANNEL_3);

    // FL_DMA_ClearFlag_TransferComplete(DMA, FL_DMA_CHANNEL_3);
    // FL_DMA_EnableIT_TransferComplete(DMA, FL_DMA_CHANNEL_3); // 配置DMA全程中断

    xDMA_Gloabal_NVIC_Init();
}

// void SD_SPI_DMA_Config(uint8_t *txbuffer, uint8_t *rxbuffer, uint32_t length)
// {

//     FL_SPI_Disable(SPI1); // 清除收发缓存寄存器
//     FL_DMA_ConfigTypeDef DMA_ConfigStruct = {0};
//     DMA_ConfigStruct.peripheralAddress = (uint32_t)(&(SPI1->TXBUF));
//     DMA_ConfigStruct.memoryAddress0 = (uint32_t)txbuffer; // 配置DMA_RAM地址
//     DMA_ConfigStruct.transmissionCount = length - 1;      // 配置DMA传输长度
//     FL_DMA_StartTransmission(DMA, &DMA_ConfigStruct, FL_DMA_CHANNEL_2);

//     DMA_ConfigStruct.peripheralAddress = (uint32_t)(&(SPI1->RXBUF));
//     DMA_ConfigStruct.memoryAddress0 = (uint32_t)rxbuffer; // 配置DMA_RAM地址
//     DMA_ConfigStruct.transmissionCount = length - 1;      // 配置DMA传输长度
//     FL_DMA_StartTransmission(DMA, &DMA_ConfigStruct, FL_DMA_CHANNEL_3);
//     FL_SPI_Enable(SPI1);
// }

// uint8_t sd_spi_read_dma(uint8_t *txbuf, uint8_t *rxbuf, uint32_t len)
// {
//     SD_SPI_DMA_Config(txbuf, rxbuf, len);
//     while (!FL_DMA_IsActiveFlag_TransferComplete(DMA, FL_DMA_CHANNEL_3))
//         ;
//     FL_DMA_ClearFlag_TransferComplete(DMA, FL_DMA_CHANNEL_3);
//     // while(FL_SPI_IsActiveFlag_Busy(SPI1));
//     return 0;
// }

// LCD
void LCD_SPI_DMA_Init(void)
{
    FL_NVIC_ConfigTypeDef InterruptConfigStruct;
    FL_DMA_InitTypeDef DMA_InitStruct = {0};

    DMA_InitStruct.circMode = FL_DISABLE;
    DMA_InitStruct.dbufMode = FL_DISABLE;
    DMA_InitStruct.dataSize = FL_DMA_BANDWIDTH_16B;
    DMA_InitStruct.direction = FL_DMA_DIR_RAM_TO_PERIPHERAL;

    DMA_InitStruct.periphAddress = FL_DMA_CHANNEL_SPI0_TX;
    DMA_InitStruct.peripheralAddressIncMode = FL_DMA_PERIPHERAL_INC_MODE_NOCHANGE;
    DMA_InitStruct.memoryAddressIncMode = FL_DMA_MEMORY_INC_MODE_INCREASE;
    DMA_InitStruct.priority = FL_DMA_PRIORITY_HIGH;
    (void)FL_DMA_Init(DMA, &DMA_InitStruct, LCD_DMA_CH);

    FL_DMA_Enable(DMA);

    xDMA_Gloabal_NVIC_Init();
}

extern void lcd_spi_datawidth_set(uint8_t datawidth);

void LCD_SPI_DMA_Config(uint16_t *buffer, uint32_t length)
{

    lcd_spi_datawidth_set(16);

    FL_DMA_ConfigTypeDef DMA_ConfigStruct = {0};
    DMA_ConfigStruct.peripheralAddress = (uint32_t)(&(SPI0->TXBUF));
    DMA_ConfigStruct.memoryAddress0 = (uint32_t)buffer; // 配置DMA_RAM地址
    DMA_ConfigStruct.transmissionCount = length - 1;    // 配置DMA传输长度
    FL_DMA_StartTransmission(DMA, &DMA_ConfigStruct, LCD_DMA_CH);

}

void LCD_SPI_DMA_Transmit(uint16_t *buffer, uint32_t length)
{
		uint32_t timeout = 0;
    g_lcd_tx_complete_flag = 0;
    LCD_SPI_DMA_Config(buffer, length);
    while (!g_lcd_tx_complete_flag && timeout++<1000)
        ;
		if(timeout>1000)g_lcd_tx_complete_flag = 1;
}
