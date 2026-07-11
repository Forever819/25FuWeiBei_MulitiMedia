// Encoding: GBK-2312
#include "LCD.h"
#include "LCD_font.H"
#include "ff.h"
#include "uni2gb_table.h"
#include "HAL_SPI.h"
#include "HAL_DMA.h"

#include <stdlib.h>
#include <string.h>
#include "stdarg.h"

#define HZK16_FONT_BYTES 32
#define font_height 16
#define font_width 8

_lcd_dev lcddev;
u16 POINT_COLOR = 0x0f0f, BACK_COLOR = 0xFFFF;
extern FIL g_hzk_fp; // 需要在外部定义并初始化
/*****************************************************************************
 * @name       :void LCD_WR_REG(u8 data)
 * @date       :2018-08-09
 * @function   :Write an 8-bit command to the LCD screen
 * @parameters :data:Command value to be written
 * @retvalue   :None
 ******************************************************************************/
void LCD_WR_REG(u8 data)
{
	LCD_RS_CLR;
	lcd_spi_read_write_8bit(data);
}

/*****************************************************************************
 * @name       :void LCD_WR_DATA(u8 data)
 * @date       :2018-08-09
 * @function   :Write an 8-bit data to the LCD screen
 * @parameters :data:data value to be written
 * @retvalue   :None
 ******************************************************************************/
void LCD_WR_DATA(u8 data)
{
	LCD_RS_SET;
	lcd_spi_read_write_8bit(data);
}

u8 LCD_RD_DATA(void)
{
	u8 data;
	LCD_RS_SET;
	data = lcd_spi_read_write_8bit(0xFF);
	return data;
}

/*****************************************************************************
 * @name       :void LCD_WriteReg(u8 LCD_Reg, u16 LCD_RegValue)
 * @date       :2018-08-09
 * @function   :Write data into registers
 * @parameters :LCD_Reg:Register address
				LCD_RegValue:Data to be written
 * @retvalue   :None
******************************************************************************/
void LCD_WriteReg(u8 LCD_Reg, u16 LCD_RegValue)
{
	LCD_WR_REG(LCD_Reg);
	LCD_WR_DATA(LCD_RegValue);
}

u8 LCD_ReadReg(u8 LCD_Reg)
{
	LCD_WR_REG(LCD_Reg);
	return LCD_RD_DATA();
}

/*****************************************************************************
 * @name       :void LCD_WriteRAM_Prepare(void)
 * @date       :2018-08-09
 * @function   :Write GRAM
 * @parameters :None
 * @retvalue   :None
 ******************************************************************************/
void LCD_WriteRAM_Prepare(void)
{
	LCD_WR_REG(lcddev.wramcmd);
}

void LCD_ReadRAM_Prepare(void)
{
	LCD_WR_REG(lcddev.rramcmd);
}

/*****************************************************************************
 * @name       :void Lcd_WriteData_16Bit(u16 Data)
 * @date       :2018-08-09
 * @function   :Write an 16-bit command to the LCD screen
 * @parameters :Data:Data to be written
 * @retvalue   :None
 ******************************************************************************/
void Lcd_WriteData_16Bit(u16 Data)
{
	LCD_RS_SET;
	lcd_spi_read_write_16bit(Data);
}

u16 Color_To_565(u8 r, u8 g, u8 b)
{
	return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3);
}

u16 Lcd_ReadData_16Bit(void)
{
	u8 r, g, b;
	LCD_RS_SET;

	// dummy data
	lcd_spi_read_write_8bit(0xFF);
	// 8bit:red data
	// 16bit:red and green data
	r = lcd_spi_read_write_8bit(0xFF);

	// 8bit:green data
	// 16bit:blue data
	g = lcd_spi_read_write_8bit(0xFF);

	// blue data
	b = lcd_spi_read_write_8bit(0xFF);
	// r >>= 8;
	// g >>= 8;
	// b >>= 8;

	return Color_To_565(r, g, b);
}

u16 LCD_ReadPoint(u16 x, u16 y)
{
	LCD_SetCursor(x, y);
	LCD_ReadRAM_Prepare();
	return Lcd_ReadData_16Bit();
}

/*****************************************************************************
 * @name       :void LCD_Clear(u16 Color)
 * @date       :2018-08-09
 * @function   :Full screen filled LCD screen
 * @parameters :color:Filled color
 * @retvalue   :None
 ******************************************************************************/
void LCD_Clear(u16 Color)
{
	LCD_SetWindows(0, 0, lcddev.width - 1, lcddev.height - 1);
	LCD_RS_SET;
	LCD_CS(0);
	for (uint16_t i = 0; i < lcddev.height; i++)
	{
		for (uint16_t m = 0; m < lcddev.width; m++)
		{
			lcd_spi_read_write_16bit(Color);
			// lcd_spi_read_write_16bit_NoSSN_Fast(Color);
		}
	}
	LCD_CS(1);
}

/*****************************************************************************
 * @name       :void LCD_Clear(u16 Color)
 * @date       :2018-08-09
 * @function   :Initialization LCD screen GPIO
 * @parameters :None
 * @retvalue   :None
 ******************************************************************************/
void LCD_GPIOInit(void)
{
	FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

	GPIO_InitStruct.pin = LCD_RS;
	GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
	GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
	GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
	GPIO_InitStruct.analogSwitch = FL_DISABLE;
	GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
	(void)FL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	GPIO_InitStruct.pin = LCD_RST;
	(void)FL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}

/*****************************************************************************
 * @name       :void LCD_RESET(void)
 * @date       :2018-08-09
 * @function   :Reset LCD screen
 * @parameters :None
 * @retvalue   :None
 ******************************************************************************/
void LCD_RESET(void)
{
	LCD_RST_SET;
	FL_DelayMs(50);
	LCD_RST_CLR;
	FL_DelayMs(100);
	LCD_RST_SET;
	FL_DelayMs(50);
}

/*****************************************************************************
 * @name       :void LCD_RESET(void)
 * @date       :2018-08-09
 * @function   :Initialization LCD screen
 * @parameters :None
 * @retvalue   :None
 ******************************************************************************/
void LCD_Init(void)
{

	lcd_spi_init();
	LCD_GPIOInit();
	LCD_RESET();
	//*************3.2 ILI9341 IPS?????**********//
	LCD_WR_REG(0xCF);
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0xC1);
	LCD_WR_DATA(0x30);

	LCD_WR_REG(0xED);
	LCD_WR_DATA(0x64);
	LCD_WR_DATA(0x03);
	LCD_WR_DATA(0X12);
	LCD_WR_DATA(0X81);

	LCD_WR_REG(0xE8);
	LCD_WR_DATA(0x85);
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0x78);

	LCD_WR_REG(0xCB);
	LCD_WR_DATA(0x39);
	LCD_WR_DATA(0x2C);
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0x34);
	LCD_WR_DATA(0x02);

	LCD_WR_REG(0xF7);
	LCD_WR_DATA(0x20);

	LCD_WR_REG(0xEA);
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0x00);

	LCD_WR_REG(0xC0);  // Power control
	LCD_WR_DATA(0x13); // VRH[5:0]

	LCD_WR_REG(0xC1);  // Power control
	LCD_WR_DATA(0x13); // SAP[2:0];BT[3:0]

	LCD_WR_REG(0xC5);  // VCM control
	LCD_WR_DATA(0x1C); // 22
	LCD_WR_DATA(0x35); // 35

	LCD_WR_REG(0xC7);  // VCM control2
	LCD_WR_DATA(0xC8); // AF

	LCD_WR_REG(0x21);

	LCD_WR_REG(0x36); // Memory Access Control
	LCD_WR_DATA(0x08);

	LCD_WR_REG(0xB6);
	LCD_WR_DATA(0x0A);
	LCD_WR_DATA(0xA2);

	LCD_WR_REG(0x3A);
	LCD_WR_DATA(0x55);

	LCD_WR_REG(0xF6); // Interface Control
	LCD_WR_DATA(0x01);
	LCD_WR_DATA(0x30); // MCU

	LCD_WR_REG(0xB1); // VCM control
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0x1B);

	LCD_WR_REG(0xF2); // 3Gamma Function Disable
	LCD_WR_DATA(0x00);

	LCD_WR_REG(0x26); // Gamma curve selected
	LCD_WR_DATA(0x01);

	LCD_WR_REG(0xE0); // Set Gamma
	LCD_WR_DATA(0x0F);
	LCD_WR_DATA(0x35);
	LCD_WR_DATA(0x31);
	LCD_WR_DATA(0x0B);
	LCD_WR_DATA(0x0E);
	LCD_WR_DATA(0x06);
	LCD_WR_DATA(0x49);
	LCD_WR_DATA(0xA7);
	LCD_WR_DATA(0x33);
	LCD_WR_DATA(0x07);
	LCD_WR_DATA(0x0F);
	LCD_WR_DATA(0x03);
	LCD_WR_DATA(0x0C);
	LCD_WR_DATA(0x0A);
	LCD_WR_DATA(0x00);

	LCD_WR_REG(0XE1); // Set Gamma
	LCD_WR_DATA(0x00);
	LCD_WR_DATA(0x0A);
	LCD_WR_DATA(0x0F);
	LCD_WR_DATA(0x04);
	LCD_WR_DATA(0x11);
	LCD_WR_DATA(0x08);
	LCD_WR_DATA(0x36);
	LCD_WR_DATA(0x58);
	LCD_WR_DATA(0x4D);
	LCD_WR_DATA(0x07);
	LCD_WR_DATA(0x10);
	LCD_WR_DATA(0x0C);
	LCD_WR_DATA(0x32);
	LCD_WR_DATA(0x34);
	LCD_WR_DATA(0x0F);

	LCD_WR_REG(0x11); // Exit Sleep
	FL_DelayMs(120);
	LCD_WR_REG(0x29); // Display on

	LCD_direction(USE_HORIZONTAL);
	LCD_Clear(WHITE);
	printf("LCD Init Success!\r\n");
}

/*****************************************************************************
 * @name       :void LCD_SetWindows(u16 xStar, u16 yStar,u16 xEnd,u16 yEnd)
 * @date       :2018-08-09
 * @function   :Setting LCD display window
 * @parameters :xStar:the bebinning x coordinate of the LCD display window
								yStar:the bebinning y coordinate of the LCD display window
								xEnd:the endning x coordinate of the LCD display window
								yEnd:the endning y coordinate of the LCD display window
 * @retvalue   :None
******************************************************************************/
void LCD_SetWindows(u16 xStar, u16 yStar, u16 xEnd, u16 yEnd)
{
	LCD_WR_REG(lcddev.setxcmd);
	LCD_WR_DATA(xStar >> 8);
	LCD_WR_DATA(0x00FF & xStar);
	LCD_WR_DATA(xEnd >> 8);
	LCD_WR_DATA(0x00FF & xEnd);

	LCD_WR_REG(lcddev.setycmd);
	LCD_WR_DATA(yStar >> 8);
	LCD_WR_DATA(0x00FF & yStar);
	LCD_WR_DATA(yEnd >> 8);
	LCD_WR_DATA(0x00FF & yEnd);

	LCD_WriteRAM_Prepare();
}

/*****************************************************************************
 * @name       :void LCD_SetCursor(u16 Xpos, u16 Ypos)
 * @date       :2018-08-09
 * @function   :Set coordinate value
 * @parameters :Xpos:the  x coordinate of the pixel
								Ypos:the  y coordinate of the pixel
 * @retvalue   :None
******************************************************************************/
void LCD_SetCursor(u16 Xpos, u16 Ypos)
{
	LCD_SetWindows(Xpos, Ypos, Xpos, Ypos);
}

/*****************************************************************************
 * @name       :void LCD_direction(u8 direction)
 * @date       :2018-08-09
 * @function   :Setting the display direction of LCD screen
 * @parameters :direction:0-0 degree
						  1-90 degree
													2-180 degree
													3-270 degree
 * @retvalue   :None
******************************************************************************/
void LCD_direction(u8 direction)
{
	lcddev.setxcmd = 0x2A;
	lcddev.setycmd = 0x2B;
	lcddev.wramcmd = 0x2C;
	lcddev.rramcmd = 0x2E;
	lcddev.dir = direction % 4;
	switch (lcddev.dir)
	{
	case 0:
		lcddev.width = LCD_W;
		lcddev.height = LCD_H;
		LCD_WriteReg(0x36, (1 << 3) | (0 << 6) | (0 << 7)); // BGR==1,MY==0,MX==0,MV==0
		break;
	case 1:
		lcddev.width = LCD_H;
		lcddev.height = LCD_W;
		LCD_WriteReg(0x36, (1 << 3) | (0 << 7) | (1 << 6) | (1 << 5)); // BGR==1,MY==1,MX==0,MV==1
		break;
	case 2:
		lcddev.width = LCD_W;
		lcddev.height = LCD_H;
		LCD_WriteReg(0x36, (1 << 3) | (1 << 6) | (1 << 7)); // BGR==1,MY==0,MX==0,MV==0
		break;
	case 3:
		lcddev.width = LCD_H;
		lcddev.height = LCD_W;
		LCD_WriteReg(0x36, (1 << 3) | (1 << 7) | (1 << 5)); // BGR==1,MY==1,MX==0,MV==1
		break;
	default:
		break;
	}
}

u16 LCD_Read_ID(void)
{
	u8 i, val[3] = {0};
	for (i = 1; i < 4; i++)
	{
		LCD_WR_REG(0xD9);
		LCD_WR_DATA(0x10 + i);
		LCD_WR_REG(0xD3);
		val[i - 1] = LCD_RD_DATA();
	}
	lcddev.id = val[1];
	lcddev.id <<= 8;
	lcddev.id |= val[2];
	return lcddev.id;
}

void ILI9341_SetScrollArea(uint16_t top, uint16_t scroll, uint16_t bottom)
{
    LCD_WR_REG(0x33);         // Vertical Scrolling Definition
    LCD_WR_DATA(top >> 8);
    LCD_WR_DATA(top & 0xFF);
    LCD_WR_DATA(scroll >> 8);
    LCD_WR_DATA(scroll & 0xFF);
    LCD_WR_DATA(bottom >> 8);
    LCD_WR_DATA(bottom & 0xFF);
}

void ILI9341_SetScroll(uint16_t offset)
{
    LCD_WR_REG(0x37);        // Vertical Scrolling Start Address
    LCD_WR_DATA(offset >> 8);
    LCD_WR_DATA(offset & 0xFF);
}

//////////////////////////////////////Fuction for GUI printing////////////////////////////////////

/*****************************************************************************
 * @name       :void LCD_DrawPoint(u16 x,u16 y)
 * @date       :2018-08-09
 * @function   :Write a pixel data at a specified location
 * @parameters :x:the x coordinate of the pixel
				y:the y coordinate of the pixel
 * @retvalue   :None
******************************************************************************/
void LCD_DrawPoint(u16 x, u16 y)
{
	LCD_SetCursor(x, y);
	Lcd_WriteData_16Bit(POINT_COLOR);
}

void LCD_DrawColorPoint(u16 x, u16 y, u16 color)
{
	LCD_SetCursor(x, y);
	Lcd_WriteData_16Bit(color);
}
/*******************************************************************
 * @name       :void LCD_Fill(u16 sx,u16 sy,u16 ex,u16 ey,u16 color)
 * @date       :2018-08-09
 * @function   :fill the specified area
 * @parameters :sx:the bebinning x coordinate of the specified area
				sy:the bebinning y coordinate of the specified area
								ex:the ending x coordinate of the specified area
								ey:the ending y coordinate of the specified area
								color:the filled color value
 * @retvalue   :None
********************************************************************/
void LCD_Fill(u16 sx, u16 sy, u16 ex, u16 ey, u16 color)
{
	u16 i, j;
	u16 width = ex - sx + 1;
	u16 height = ey - sy + 1;
	LCD_SetWindows(sx, sy, ex, ey);
	LCD_RS_SET;
	LCD_CS(0);
	for (i = 0; i < height; i++)
	{
		for (j = 0; j < width; j++)
		{
			lcd_spi_read_write_16bit_NoSSN_Fast(color);
		}
	}
	LCD_CS(1);
	LCD_SetWindows(0, 0, lcddev.width - 1, lcddev.height - 1);
}

void LCD_Fill_Color_Fast_No_Window(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *data)
{
	uint16_t i, j, height, width;
	height = ey - sy + 1;
	width = ex - sx + 1;

	LCD_RS_SET;
	LCD_CS(0);

	LCD_SPI_DMA_Transmit(data, width * height);

	LCD_CS(1);
}

/*******************************************************************
 * @name       :void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2)
 * @date       :2018-08-09
 * @function   :Draw a line between two points
 * @parameters :x1:the bebinning x coordinate of the line
				y1:the bebinning y coordinate of the line
								x2:the ending x coordinate of the line
								y2:the ending y coordinate of the line
 * @retvalue   :None
********************************************************************/
void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2)
{
	u16 t;
	int xerr = 0, yerr = 0, delta_x, delta_y, distance;
	int incx, incy, uRow, uCol;

	delta_x = x2 - x1;
	delta_y = y2 - y1;
	uRow = x1;
	uCol = y1;
	if (delta_x > 0)
		incx = 1;
	else if (delta_x == 0)
		incx = 0;
	else
	{
		incx = -1;
		delta_x = -delta_x;
	}
	if (delta_y > 0)
		incy = 1;
	else if (delta_y == 0)
		incy = 0;
	else
	{
		incy = -1;
		delta_y = -delta_y;
	}
	if (delta_x > delta_y)
		distance = delta_x;
	else
		distance = delta_y;
	for (t = 0; t <= distance + 1; t++)
	{
		LCD_DrawPoint(uRow, uCol);
		xerr += delta_x;
		yerr += delta_y;
		if (xerr > distance)
		{
			xerr -= distance;
			uRow += incx;
		}
		if (yerr > distance)
		{
			yerr -= distance;
			uCol += incy;
		}
	}
}

void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2)
{
	LCD_DrawLine(x1, y1, x2, y1);
	LCD_DrawLine(x1, y1, x1, y2);
	LCD_DrawLine(x1, y2, x2, y2);
	LCD_DrawLine(x2, y1, x2, y2);
}

void _draw_circle_8(int xc, int yc, int x, int y, u16 c)
{
	LCD_DrawColorPoint(xc + x, yc + y, c);

	LCD_DrawColorPoint(xc - x, yc + y, c);

	LCD_DrawColorPoint(xc + x, yc - y, c);

	LCD_DrawColorPoint(xc - x, yc - y, c);

	LCD_DrawColorPoint(xc + y, yc + x, c);

	LCD_DrawColorPoint(xc - y, yc + x, c);

	LCD_DrawColorPoint(xc + y, yc - x, c);

	LCD_DrawColorPoint(xc - y, yc - x, c);
}

void gui_circle(int xc, int yc, u16 c, int r, int fill)
{
	int x = 0, y = r, yi, d;

	d = 3 - 2 * r;

	if (fill)
	{

		while (x <= y)
		{
			for (yi = x; yi <= y; yi++)
				_draw_circle_8(xc, yc, x, yi, c);

			if (d < 0)
			{
				d = d + 4 * x + 6;
			}
			else
			{
				d = d + 4 * (x - y) + 10;
				y--;
			}
			x++;
		}
	}
	else
	{

		while (x <= y)
		{
			_draw_circle_8(xc, yc, x, y, c);
			if (d < 0)
			{
				d = d + 4 * x + 6;
			}
			else
			{
				d = d + 4 * (x - y) + 10;
				y--;
			}
			x++;
		}
	}
}

void Draw_Circle_Helper(u16 x0, u16 y0, u16 c, u8 cn)
{
	s16 f = 1 - c;
	s16 ddF_x = 1;
	s16 ddF_y = -2 * c;
	u16 x = 0;
	u16 y = c;
	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x;
		if (cn & 0x4)
		{
			LCD_DrawPoint(x0 + x, y0 + y);
			LCD_DrawPoint(x0 + y, y0 + x);
		}
		if (cn & 0x2)
		{
			LCD_DrawPoint(x0 + x, y0 - y);
			LCD_DrawPoint(x0 + y, y0 - x);
		}
		if (cn & 0x8)
		{
			LCD_DrawPoint(x0 - y, y0 + x);
			LCD_DrawPoint(x0 - x, y0 + y);
		}
		if (cn & 0x1)
		{
			LCD_DrawPoint(x0 - y, y0 - x);
			LCD_DrawPoint(x0 - x, y0 - y);
		}
	}
}

void Fill_Circle_Helper(u16 x0, u16 y0, u16 c, u8 cn, u16 delta)
{
	s16 f = 1 - c;
	s16 ddF_x = 1;
	s16 ddF_y = -2 * c;
	u16 x = 0;
	u16 y = c;

	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x;

		if (cn & 0x1)
		{
			LCD_DrawLine(x0 + x, y0 - y, x0 + x, y0 + y + 1 + delta);
			LCD_DrawLine(x0 + y, y0 - x, x0 + y, y0 + x + 1 + delta);
		}
		if (cn & 0x2)
		{
			LCD_DrawLine(x0 - x, y0 - y, x0 - x, y0 + y + 1 + delta);
			LCD_DrawLine(x0 - y, y0 - x, x0 - y, y0 + x + 1 + delta);
		}
	}
}

void LCD_DrawRoundRectangle(u16 x1, u16 y1, u16 x2, u16 y2, u16 c)
{
	LCD_DrawLine(x1 + c, y1, x2 - c, y1);
	LCD_DrawLine(x1, y1 + c, x1, y2 - c);
	LCD_DrawLine(x1 + c, y2, x2 - c, y2);
	LCD_DrawLine(x2, y1 + c, x2, y2 - c);
	Draw_Circle_Helper(x1 + c, y1 + c, c, 1);
	Draw_Circle_Helper(x2 - c, y1 + c, c, 2);
	Draw_Circle_Helper(x2 - c, y2 - c, c, 4);
	Draw_Circle_Helper(x1 + c, y2 - c, c, 8);
}

void LCD_FillRoundRectangle(u16 x1, u16 y1, u16 x2, u16 y2, u16 c)
{
	LCD_Fill(x1 + c, y1, x2 - c, y2 + 1, POINT_COLOR);
	Fill_Circle_Helper(x2 - c, y1 + c, c, 1, (y2 - y1 + 1) - 2 * c - 1);
	Fill_Circle_Helper(x1 + c, y1 + c, c, 2, (y2 - y1 + 1) - 2 * c - 1);
}

void Draw_Triangle(u16 x0, u16 y0, u16 x1, u16 y1, u16 x2, u16 y2)
{
	LCD_DrawLine(x0, y0, x1, y1);
	LCD_DrawLine(x1, y1, x2, y2);
	LCD_DrawLine(x2, y2, x0, y0);
}

static void _swap(u16 *a, u16 *b)
{
	u16 tmp;
	tmp = *a;
	*a = *b;
	*b = tmp;
}

/*****************************************************************************
 * @name       :void Fill_Triangel(u16 x0,u16 y0,u16 x1,u16 y1,u16 x2,u16 y2)
 * @date       :2018-08-09
 * @function   :filling a triangle at a specified position
 * @parameters :x0:the bebinning x coordinate of the triangular edge
				y0:the bebinning y coordinate of the triangular edge
								x1:the vertex x coordinate of the triangular
								y1:the vertex y coordinate of the triangular
								x2:the ending x coordinate of the triangular edge
								y2:the ending y coordinate of the triangular edge
 * @retvalue   :None
******************************************************************************/
void Fill_Triangle(u16 x0, u16 y0, u16 x1, u16 y1, u16 x2, u16 y2)
{
	u16 a, b, y, last;
	int dx01, dy01, dx02, dy02, dx12, dy12;
	long sa = 0;
	long sb = 0;
	if (y0 > y1)
	{
		_swap(&y0, &y1);
		_swap(&x0, &x1);
	}
	if (y1 > y2)
	{
		_swap(&y2, &y1);
		_swap(&x2, &x1);
	}
	if (y0 > y1)
	{
		_swap(&y0, &y1);
		_swap(&x0, &x1);
	}
	if (y0 == y2)
	{
		a = b = x0;
		if (x1 < a)
		{
			a = x1;
		}
		else if (x1 > b)
		{
			b = x1;
		}
		if (x2 < a)
		{
			a = x2;
		}
		else if (x2 > b)
		{
			b = x2;
		}
		LCD_Fill(a, y0, b, y0, POINT_COLOR);
		return;
	}
	dx01 = x1 - x0;
	dy01 = y1 - y0;
	dx02 = x2 - x0;
	dy02 = y2 - y0;
	dx12 = x2 - x1;
	dy12 = y2 - y1;

	if (y1 == y2)
	{
		last = y1;
	}
	else
	{
		last = y1 - 1;
	}
	for (y = y0; y <= last; y++)
	{
		a = x0 + sa / dy01;
		b = x0 + sb / dy02;
		sa += dx01;
		sb += dx02;
		if (a > b)
		{
			_swap(&a, &b);
		}
		LCD_Fill(a, y, b, y, POINT_COLOR);
	}
	sa = dx12 * (y - y1);
	sb = dx02 * (y - y0);
	for (; y <= y2; y++)
	{
		a = x1 + sa / dy12;
		b = x0 + sb / dy02;
		sa += dx12;
		sb += dx02;
		if (a > b)
		{
			_swap(&a, &b);
		}
		LCD_Fill(a, y, b, y, POINT_COLOR);
	}
}
void LCD_ShowChar(u16 x, u16 y, u16 font_color, u16 background_color, u8 ch, u8 mode)
{
	u8 temp;
	u8 pos, t;
	u16 colortemp = POINT_COLOR;

	// 检查是否为可显示ASCII字符
	if (ch < ' ' || ch > '~')
		return;

	ch = ch - ' ';
	LCD_SetWindows(x, y, x + font_height / 2 - 1, y + font_height - 1);

	if (!mode)
	{
		for (pos = 0; pos < font_height; pos++)
		{
			temp = asc2_1608[ch][pos];
			for (t = 0; t < font_height / 2; t++)
			{
				if (temp & 0x01)
					Lcd_WriteData_16Bit(font_color);
				else
					Lcd_WriteData_16Bit(background_color);
				temp >>= 1;
			}
		}
	}
	else
	{
		for (pos = 0; pos < font_height; pos++)
		{
			temp = asc2_1608[ch][pos];
			for (t = 0; t < font_height / 2; t++)
			{
				POINT_COLOR = font_color;
				if (temp & 0x01)
					LCD_DrawPoint(x + t, y + pos);
				temp >>= 1;
			}
		}
	}
	POINT_COLOR = colortemp;
	LCD_SetWindows(0, 0, lcddev.width - 1, lcddev.height - 1);
}

//注释的部分是实现unicode 转gbk后再查SD卡内部的hzk16位图
//但是需要反查ffunicode的表来实现gbk映射，
//实际上当 ffconfig.h 的FF_LFN_UNICODE值为0的时候
//会自动将文件的fno.name转存gbk 已经查表一次了
//extern const WCHAR uni2oem936[];
//extern const uint16_t ff_uni2gb_count;
//static int unicode_to_gb2312(uint32_t code, uint8_t *qu, uint8_t *wei)
//static uint8_t utf8_next(const char *s, uint32_t *cp)
//{
//	const uint8_t *p = (const uint8_t *)s;
//	if (p[0] < 0x80)
//	{
//		*cp = p[0];
//		return 1;
//	}
//	else if ((p[0] & 0xE0) == 0xC0)
//	{
//		*cp = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
//		return 2;
//	}
//	else if ((p[0] & 0xF0) == 0xE0)
//	{
//		*cp = ((p[0] & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
//		return 3;
//	}
//	else if ((p[0] & 0xF8) == 0xF0)
//	{
//		*cp = ((p[0] & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F);
//		return 4;
//	}
//	return 0;
//}
//{
//    // 遍历映射表，找到对应的 GB2312 编码
//    for (size_t i = 0; i < uni2gb_count; i++) {
//        if (uni2gb_table[i].unicode == code) {
//            // 找到了匹配的 Unicode 字符
//            *qu = (uni2gb_table[i].gb2312 >> 8) & 0xFF; // 获取高字节
//            *wei = uni2gb_table[i].gb2312 & 0xFF;      // 获取低字节
//            return 1;  // 成功找到映射
//        }
//    }
//    return 0;  // 没有找到对应的映射
//}

//static int unicode_to_gb2312(uint32_t code, uint8_t *qu, uint8_t *wei)
//{
//    // 遍历映射表，找到对应的 GB2312 编码
//    for (size_t i = 0; i < ff_uni2gb_count; i+=2) {
//        if (uni2oem936[i] == code) {
//            // 找到了匹配的 Unicode 字符
//            *qu = (uni2oem936[i+1] >> 8) & 0xFF; // 获取高字节
//            *wei = uni2oem936[i+1] & 0xFF;      // 获取低字节
//            return 1;  // 成功找到映射
//        }
//    }
//		printf("code %d not found\r\n",code);
//    return 0;  // 没有找到对应的映射
//}

//static uint32_t HZK16_offset(uint8_t qu, uint8_t wei)
//{
//	return ((qu - 0xA1) * 94 + (wei - 0xA1)) * HZK16_FONT_BYTES;
//}

//void LCD_DrawHZK16(FIL *fp, uint8_t qu, uint8_t wei, uint16_t x, uint16_t y, uint16_t color)
//{
//	uint8_t buf[HZK16_FONT_BYTES];
//	UINT br;
//	f_lseek(fp, HZK16_offset(qu, wei));
//	f_read(fp, buf, HZK16_FONT_BYTES, &br);

//	for (uint8_t row = 0; row < 16; row++)
//	{
//		uint16_t line = (buf[row * 2] << 8) | buf[row * 2 + 1];
//		for (uint8_t col = 0; col < 16; col++)
//		{
//			if (line & (0x8000 >> col))
//				LCD_DrawColorPoint(x + col, y + row, color);
//		}
//	}
//}

//void LCD_ShowString(u16 x, u16 y, u16 font_color, u16 background_color, u8 *p, u8 mode)
//{
//	u16 current_x = x;
//	u16 current_y = y;
//	const char *str = (const char *)p;

//	while (*str)
//	{
//		// 检查边界
//		if (current_x > (lcddev.width - 1) || current_y > (lcddev.height - 1))
//			return;

//		uint32_t cp;
//		uint8_t step = utf8_next(str, &cp);

//		if (!step)
//		{
//			printf("failed %s\r\n",str);
//			break;
//		}

//		if (cp < 0x80) // ASCII字符
//		{
//			// 检查是否为可显示ASCII字符
//			if (cp >= ' ' && cp <= '~')
//			{
//				LCD_ShowChar(current_x, current_y, font_color, background_color, (u8)cp, mode);
//				current_x += font_height / 2;
//			}
//		}
//		else // 非ASCII字符(中文等)
//		{
//			uint8_t qu, wei;

//			// 检查HZK文件是否打开
//			//            if (!(&g_hzk_fp)) {
//			//                printf("HZK file not opened!\n");
//			//                LCD_ShowChar(current_x, current_y, POINT_COLOR, BACK_COLOR, '?', font_height, mode);
//			//                current_x += font_height / 2;
//			//            }
//			// 尝试转换为GB2312
//			if (unicode_to_gb2312(cp, &qu, &wei))
//			{
//				//                printf("Display Chinese: U+%04X -> GB2312: %02X%02X\n", cp, qu, wei);
//				LCD_DrawHZK16(&g_hzk_fp, qu, wei, current_x, current_y, font_color);
//				current_x += 16;
//			}
//			else
//			{
//				printf("No GB2312 mapping for U+%04X\n", cp);
//				// 无法转换的字符显示?
//				LCD_ShowChar(current_x, current_y, font_color, background_color, '?', mode);
//				current_x += font_height / 2;
//			}
//		}

//		str += step;

//		// 简单的换行处理（可选）
//		if (current_x > (lcddev.width - 16))
//		{
//			current_x = x;
//			current_y += (font_height > 16) ? font_height : 16;
//		}
//	}
//}

static uint32_t HZK16_offset(uint8_t qu, uint8_t wei)
{
	return ((qu - 0xA1) * 94 + (wei - 0xA1)) * HZK16_FONT_BYTES;
}

void LCD_DrawHZK16(FIL *fp, uint8_t qu, uint8_t wei, uint16_t x, uint16_t y, uint16_t color)
{
	uint8_t buf[HZK16_FONT_BYTES];
	UINT br;
	f_lseek(fp, HZK16_offset(qu, wei));
	f_read(fp, buf, HZK16_FONT_BYTES, &br);

	for (uint8_t row = 0; row < 16; row++)
	{
		uint16_t line = (buf[row * 2] << 8) | buf[row * 2 + 1];
		for (uint8_t col = 0; col < 16; col++)
		{
			if (line & (0x8000 >> col))
				LCD_DrawColorPoint(x + col, y + row, color);
		}
	}
}

//实现了汉字的显示 但是如果需要显示c文件内的静态汉字 需要用gbk编码c文件！
void LCD_ShowString(u16 x, u16 y, u16 font_color, u16 background_color, u8 *p, u8 mode)
{
		u16 cur_x = x;
    u16 cur_y = y;
		const char *str = (char*)p;
    while (*str)
    {
        if ((uint8_t)*str < 0x80) // ASCII
        {
            LCD_ShowChar(cur_x, cur_y, font_color, background_color, *str, 0);
            cur_x += 8;
            str++;
        }
        else // 双字节 GBK
        {
            uint8_t qu  = (uint8_t)str[0];
            uint8_t wei = (uint8_t)str[1];

            // 显示汉字（直接用 HZK16）
            LCD_DrawHZK16(&g_hzk_fp, qu, wei, cur_x, cur_y, font_color);

            cur_x += 16;
            str += 2;
        }

        if (cur_x > (lcddev.width - 16))
        {
            cur_x = x;
            cur_y += 16;
        }
    }
}


int LCD_get_text_width(const char *s)
{
    int width = 0;
    while (*s)
    {
        if ((*s & 0x80) == 0) {
            width += 8;  // ASCII
            s++;
        } else {
            width += 16; // 中文
            s += 3;      // UTF-8 汉字 3字节
        }
    }
    return width;
}
void LCD_printf(uint16_t x, uint16_t y, u16 font_color, u16 background_color,u8 mode, const char *format, ...)
{
	va_list args;	  // 定义一个 va_list 类型的变量，用于存储参数列表
	char buffer[128]; // 定义一个足够大的缓冲区

	// 1. 初始化 va_list，使其指向第一个可变参数
	va_start(args, format);

	// 2. 使用 vnsprintf（va_list 版本的 snprintf）将可变参数格式化到缓冲区
	// vsnprintf 是安全的，因为它会检查缓冲区大小，防止溢出
	vsnprintf(buffer, sizeof(buffer), format, args);

	// 3. 结束 va_list
	va_end(args);

	LCD_ShowString(x, y, font_color, background_color, (uint8_t *)buffer, mode);
}

void LCD_printf_center(uint16_t y, u16 font_color, u16 background_color,u8 mode, const char *format, ...)
{
	va_list args;	  // 定义一个 va_list 类型的变量，用于存储参数列表
	char buffer[128]; // 定义一个足够大的缓冲区

	// 1. 初始化 va_list，使其指向第一个可变参数
	va_start(args, format);

	// 2. 使用 vnsprintf（va_list 版本的 snprintf）将可变参数格式化到缓冲区
	// vsnprintf 是安全的，因为它会检查缓冲区大小，防止溢出
	vsnprintf(buffer, sizeof(buffer), format, args);

	// 3. 结束 va_list
	va_end(args);

	LCD_ShowString((LCD_W - LCD_get_text_width(buffer))>>1, y, font_color, background_color, (uint8_t *)buffer, mode);
}
