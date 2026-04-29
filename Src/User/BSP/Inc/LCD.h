#ifndef __LCD_H
#define __LCD_H		
#include "fm33fk5xx_fl.h"



typedef struct  
{										    
	u16 width;			
	u16 height;			
	u16 id;				
	u8  dir;			
	u16	 wramcmd;		
	u16  rramcmd;  
	u16  setxcmd;		
	u16  setycmd;		
}_lcd_dev; 	


extern _lcd_dev lcddev;	

//set display rotation
//0	:No rotation
//1	:90 CW
//2	:180 CW
//3	:270 CW
#define USE_HORIZONTAL  0 

#define LCD_W 240
#define LCD_H 320
	   
extern u16  POINT_COLOR;  
extern u16  BACK_COLOR;


	 
#define LCD_RS  FL_GPIO_PIN_2
#define LCD_RST FL_GPIO_PIN_15

#define	LCD_RS_SET	FL_GPIO_SetOutputPin(GPIOF, LCD_RS)   	  
#define	LCD_RST_SET	FL_GPIO_SetOutputPin(GPIOE, LCD_RST)  
						    
#define	LCD_RS_CLR	FL_GPIO_ResetOutputPin(GPIOF, LCD_RS)     
#define	LCD_RST_CLR	FL_GPIO_ResetOutputPin(GPIOE, LCD_RST)

				
#define WHITE       0xFFFF
#define BLACK      	0x0000	  
#define BLUE       	0x001F  
#define BRED        0XF81F 
#define GRED 		0XFFE0 
#define GBLUE		0X07FF 
#define RED         0xF800
#define MAGENTA     0xF81F 
#define GREEN       0x07E0
#define CYAN        0x7FFF 
#define YELLOW      0xFFE0
#define BROWN 		0XBC40 
#define BRRED 		0XFC07 
#define GRAY  		0X8430 
#define DARKBLUE    0X01CF	
#define LIGHTBLUE   0X7D7C	
#define GRAYBLUE    0X5458 
#define LIGHTGREEN  0X841F 
#define LIGHTGRAY   0XEF5B 
#define LGRAY 		0XC618 
#define LGRAYBLUE   0XA651 
#define LBBLUE      0X2B12 
	   
#define List_BackGround_Color 0xef7d

void LCD_Init(void);
void LCD_Clear(u16 Color);	 
void LCD_SetCursor(u16 Xpos, u16 Ypos);
void LCD_DrawPoint(u16 x,u16 y);
u16  LCD_ReadPoint(u16 x,u16 y);
void LCD_SetWindows(u16 xStar, u16 yStar,u16 xEnd,u16 yEnd);
void LCD_direction(u8 direction );
u16 LCD_Read_ID(void);	

void LCD_Fill_Color_Fast_No_Window(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t *data);
void LCD_Fill(u16 sx,u16 sy,u16 ex,u16 ey,u16 color);

void LCD_DrawColorPoint(u16 x,u16 y,u16 color);
void LCD_DrawLine(u16 x1, u16 y1, u16 x2, u16 y2);
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2);
void LCD_DrawFillRectangle(u16 x1, u16 y1, u16 x2, u16 y2);
void _draw_circle_8(int xc, int yc, int x, int y, u16 c);
void gui_circle(int xc, int yc,u16 c,int r, int fill);
void Draw_Circle_Helper(u16 x0, u16 y0, u16 c, u8 cn);
void Fill_Circle_Helper(u16 x0, u16 y0, u16 c, u8 cn,u16 delta);
void LCD_DrawRoundRectangle(u16 x1, u16 y1, u16 x2, u16 y2,u16 c);
void LCD_FillRoundRectangle(u16 x1, u16 y1, u16 x2, u16 y2,u16 c);
void Draw_Triangle(u16 x0,u16 y0,u16 x1,u16 y1,u16 x2,u16 y2);
void Fill_Triangle(u16 x0,u16 y0,u16 x1,u16 y1,u16 x2,u16 y2);

void LCD_printf(uint16_t x, uint16_t y, u16 font_color, u16 background_color,u8 mode, const char *format, ...);
void LCD_printf_center(uint16_t y, u16 font_color, u16 background_color,u8 mode, const char *format, ...);
int LCD_get_text_width(const char *s);
#endif  
	 
	 



