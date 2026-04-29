#include "HAL_SPI.h"
#include "HAL_DMA.h"

#define TIMEOUT_VAL (0xFFUL)				// 65535个时钟周期
volatile static uint8_t LCD_SPI_DataWidth_State = 0; // 0 8bit 1 16bit

void lcd_spi_datawidth_set(uint8_t datawidth)
{
	if (datawidth != 16)
	{
		FL_SPI_SetDataWidth(LCD_SPI, FL_SPI_DATAL_LENGTH0, FL_SPI_DATAH_LENGTH0);
		LCD_SPI_DataWidth_State = 0;
	}
	else
	{
		FL_SPI_SetDataWidth(LCD_SPI, FL_SPI_DATAL_LENGTH1, FL_SPI_DATAH_LENGTH0);
		LCD_SPI_DataWidth_State = 1;
	}
}

uint8_t lcd_spi_read_write_8bit(uint8_t data)
{

	volatile uint32_t timeout = 0;
	LCD_CS(0);

	if (LCD_SPI_DataWidth_State)
	{
		FL_SPI_SetDataWidth(LCD_SPI, FL_SPI_DATAL_LENGTH0, FL_SPI_DATAH_LENGTH0);
		LCD_SPI_DataWidth_State = 0;
	}

	FL_SPI_WriteTXBuff(LCD_SPI, data);
	// 等待发送完成
	while (!FL_SPI_IsActiveFlag_TXBuffEmpty(LCD_SPI) && timeout++ < TIMEOUT_VAL)
		;
	timeout = 0;
	while (!FL_SPI_IsActiveFlag_RXBuffFull(LCD_SPI) && timeout++ < TIMEOUT_VAL)
		;
	LCD_CS(1);
	return FL_SPI_ReadRXBuff(LCD_SPI);
}

uint16_t lcd_spi_read_write_16bit(uint16_t data)
{
	volatile uint32_t timeout = 0;
	LCD_CS(0);
	if (!LCD_SPI_DataWidth_State)
	{
		FL_SPI_SetDataWidth(LCD_SPI, FL_SPI_DATAL_LENGTH1, FL_SPI_DATAH_LENGTH0);
		LCD_SPI_DataWidth_State = 1;
	}
	//FL_SPI_WriteTXBuff(LCD_SPI, data);
	MODIFY_REG(LCD_SPI->TXBUF, (0xffffffffU << 0U), (data << 0U));

	while (!FL_SPI_IsActiveFlag_TXBuffEmpty(LCD_SPI) && timeout++ < TIMEOUT_VAL)
	 	;
	timeout = 0;
	while (!FL_SPI_IsActiveFlag_RXBuffFull(LCD_SPI) && timeout++ < TIMEOUT_VAL)
		;
	LCD_CS(1);
	return FL_SPI_ReadRXBuff(LCD_SPI);
}

void lcd_spi_read_write_16bit_NoSSN_Fast(uint16_t data)
{
	if (!LCD_SPI_DataWidth_State)
	{
		FL_SPI_SetDataWidth(LCD_SPI, FL_SPI_DATAL_LENGTH1, FL_SPI_DATAH_LENGTH0);
		LCD_SPI_DataWidth_State = 1;
	}

	//FL_SPI_WriteTXBuff(LCD_SPI, data);
	MODIFY_REG(LCD_SPI->TXBUF, (0xffffffffU << 0U), (data << 0U));
	while (!FL_SPI_IsActiveFlag_TXBuffEmpty(LCD_SPI))
	;
}

uint8_t sd_spi_read_write_byte(uint8_t data)
{
	volatile uint32_t timeout = 0;
	//FL_SPI_WriteTXBuff(SD_SPI, data);
	MODIFY_REG(SD_SPI->TXBUF, (0xffffffffU << 0U), (data << 0U));

	// 等待发送完成
	while (!FL_SPI_IsActiveFlag_TXBuffEmpty(SD_SPI) && timeout++ < TIMEOUT_VAL)
	;

	timeout = 0;
	while (!FL_SPI_IsActiveFlag_RXBuffFull(SD_SPI) && timeout++ < TIMEOUT_VAL)
	;
	// recdata = FL_SPI_ReadRXBuff(SD_SPI);

	return (uint32_t)(READ_BIT(SD_SPI->RXBUF, (0xffffffffU << 0U)) >> 0U);
}

void sd_spi_init(void)
{
	FL_SPI_InitTypeDef SPI_InitStruct = {0};
	FL_GPIO_InitTypeDef GPIO_InitStruct;
	/*   PA2: MISO  PA3:MOSI */
	GPIO_InitStruct.pin = FL_GPIO_PIN_2 | FL_GPIO_PIN_3;
	GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
	GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON2;
	GPIO_InitStruct.analogSwitch = FL_DISABLE;
	GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X4;
	(void)FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	// PA1: SCK
	GPIO_InitStruct.pin = FL_GPIO_PIN_1;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
	(void)FL_GPIO_Init(GPIOA, &GPIO_InitStruct);

	// SD_CS
	GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
	GPIO_InitStruct.pin = SD_CS_GPIO_PIN;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
	(void)FL_GPIO_Init(SD_CS_GPIO_PORT, &GPIO_InitStruct);
	FL_GPIO_SetOutputPin(SD_CS_GPIO_PORT, SD_CS_GPIO_PIN);

	SPI_InitStruct.softControl = FL_DISABLE;
	SPI_InitStruct.mode = FL_SPI_WORK_MODE_MASTER;
	SPI_InitStruct.baudRate = FL_SPI_PCLK_DIV256;
	SPI_InitStruct.bitOrder = FL_SPI_BIT_ORDER_MSB_FIRST;
	SPI_InitStruct.dataWidth_l = FL_SPI_DATAL_LENGTH0;
	SPI_InitStruct.dataWidth_h = FL_SPI_DATAH_LENGTH0;
	SPI_InitStruct.clockPhase = FL_SPI_PHASE_EDGE2;		   // 第二个时钟边沿是第一个捕捉边沿
	SPI_InitStruct.clockPolarity = FL_SPI_POLARITY_INVERT; // 串行时钟停止在高电平
	SPI_InitStruct.transferMode = FL_SPI_TRANSFER_MODE_FULL_DUPLEX;

	FL_SPI_Init(SD_SPI, &SPI_InitStruct);

//	SD_SPI_DMA_Init();
}

void lcd_spi_init(void)
{
	FL_SPI_InitTypeDef SPI_InitStruct = {0};
	FL_GPIO_InitTypeDef GPIO_InitStruct;
	/*PB1: SCK PB2:MISO PB3:MOSI */
	GPIO_InitStruct.pin = FL_GPIO_PIN_1 | FL_GPIO_PIN_2 | FL_GPIO_PIN_3;
	GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
	GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
	GPIO_InitStruct.analogSwitch = FL_DISABLE;
	GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
	(void)FL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	// LCD_CS : PB0
	FL_GPIO_SetOutputPin(GPIOB, FL_GPIO_PIN_0);
	GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
	GPIO_InitStruct.pin = FL_GPIO_PIN_0;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	(void)FL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	SPI_InitStruct.softControl = FL_DISABLE;
	SPI_InitStruct.mode = FL_SPI_WORK_MODE_MASTER;
	SPI_InitStruct.baudRate = FL_SPI_PCLK_DIV2;
	SPI_InitStruct.bitOrder = FL_SPI_BIT_ORDER_MSB_FIRST;
	SPI_InitStruct.dataWidth_l = FL_SPI_DATAL_LENGTH0;
	SPI_InitStruct.dataWidth_h = FL_SPI_DATAH_LENGTH0;
	SPI_InitStruct.clockPhase = FL_SPI_PHASE_EDGE2;		   // 第二个时钟边沿是第一个捕捉边沿
	SPI_InitStruct.clockPolarity = FL_SPI_POLARITY_INVERT; // 串行时钟停止在高电平
	SPI_InitStruct.transferMode = FL_SPI_TRANSFER_MODE_FULL_DUPLEX;

	FL_SPI_Init(LCD_SPI, &SPI_InitStruct);
	// FL_SPI_EnableTXOnlyMode(LCD_SPI);
	LCD_SPI_DMA_Init();
}
