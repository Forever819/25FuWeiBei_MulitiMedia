/*
 * @Author: Kun
 * @Date: 2025-06-30 22:05:05
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-08-06 17:13:07
 * @FilePath: \MusicPlayerVer2.3\HAL\HAL_SPI.h
 * @Description:
 *
 */
#include "fm33fk5xx_fl.h"

#define SD_SPI SPI1
#define SD_CS_GPIO_PORT GPIOA
#define SD_CS_GPIO_PIN FL_GPIO_PIN_0

#define LCD_SPI SPI0
#define LCD_CS_GPIO_PORT GPIOB
#define LCD_CS_GPIO_PIN FL_GPIO_PIN_0

#define sd_spi_speed_low() FL_SPI_SetBaudRate(SPI1, FL_SPI_PCLK_DIV256)
#define sd_spi_speed_high() FL_SPI_SetBaudRate(SPI1, FL_SPI_PCLK_DIV4) // 测试发现sd卡最大支持18Mhz APBCLK 80Mhz  spi max support 40Mhz

#define SD_CS(x)                                                                                                                                       \
	do                                                                                                                                                 \
	{                                                                                                                                                  \
		x ? SET_BIT(SD_CS_GPIO_PORT->DSET, ((SD_CS_GPIO_PIN & 0xffff) << 0x0U)) : SET_BIT(SD_CS_GPIO_PORT->DRST, ((SD_CS_GPIO_PIN & 0xffff) << 0x0U)); \
	} while (0)

#define LCD_CS(x)                                                                                                                                          \
	do                                                                                                                                                     \
	{                                                                                                                                                      \
		x ? SET_BIT(LCD_CS_GPIO_PORT->DSET, ((LCD_CS_GPIO_PIN & 0xffff) << 0x0U)) : SET_BIT(LCD_CS_GPIO_PORT->DRST, ((LCD_CS_GPIO_PIN & 0xffff) << 0x0U)); \
	} while (0) /* LCD_CS */

// #define lcd_spi_read_write_8bit(x)       SPI0_WriteAndRead_8bit(x)             		/* LCD SPI��д���� */
// #define lcd_spi_read_write_16bit(x)       SPI0_WriteAndRead_8bit(x)             	/* LCD SPI��д���� */

void lcd_spi_init(void);
uint8_t lcd_spi_read_write_8bit(uint8_t data);
uint16_t lcd_spi_read_write_16bit(uint16_t data);
void lcd_spi_read_write_16bit_NoSSN_Fast(uint16_t data);

void sd_spi_init(void);
uint8_t sd_spi_read_write_byte(uint8_t data);
