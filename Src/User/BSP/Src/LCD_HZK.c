//#include "LCD_HZK.h"
//#include "ff.h"
//#include "LCD.h"

//#define HZK16_FONT_BYTES 32
//static uint8_t utf8_next(const char *s, uint32_t *cp) {
//    const uint8_t *p = (const uint8_t*)s;
//    if (p[0] < 0x80) { *cp = p[0]; return 1; }
//    else if ((p[0]&0xE0)==0xC0){*cp=((p[0]&0x1F)<<6)|(p[1]&0x3F);return 2;}
//    else if ((p[0]&0xF0)==0xE0){*cp=((p[0]&0x0F)<<12)|((p[1]&0x3F)<<6)|(p[2]&0x3F);return 3;}
//    else if ((p[0]&0xF8)==0xF0){*cp=((p[0]&0x07)<<18)|((p[1]&0x3F)<<12)|((p[2]&0x3F)<<6)|(p[3]&0x3F);return 4;}
//    return 0;
//}

//static int unicode_to_gb2312(uint32_t code, uint8_t *qu, uint8_t *wei){
//    int low=0, high=uni2gb_count-1;
//    while(low<=high){
//        int mid=(low+high)>>1;
//        if(uni2gb_table[mid].unicode==code){
//            *qu = uni2gb_table[mid].gb2312 >> 8;
//            *wei= uni2gb_table[mid].gb2312 & 0xFF;
//            return 1;
//        } else if(uni2gb_table[mid].unicode<code) low=mid+1;
//        else high=mid-1;
//    }
//    return 0;
//}


//static uint32_t HZK16_offset(uint8_t qu, uint8_t wei){
//    return ((qu-0xA1)*94 + (wei-0xA1)) * HZK16_FONT_BYTES;
//}

//void LCD_DrawHZK16(FIL *fp, uint8_t qu, uint8_t wei, uint16_t x, uint16_t y, uint16_t color){
//    uint8_t buf[HZK16_FONT_BYTES];
//    UINT br;
//    f_lseek(fp, HZK16_offset(qu, wei));
//    f_read(fp, buf, HZK16_FONT_BYTES, &br);

//    for(uint8_t row=0; row<16; row++){
//        uint16_t line = (buf[row*2]<<8)|buf[row*2+1];
//        for(uint8_t col=0; col<16; col++){
//            if(line & (0x8000>>col))
//                LCD_DrawColorPoint(x+col, y+row, color);
//        }
//    }
//}

//void LCD_DrawUTF8Str(FIL *fp_hzk, uint16_t x_start, uint16_t y_start,uint16_t x_limit, uint16_t y_limit,const char *str, uint16_t color)
//{
//    uint32_t cp;
//		uint16_t x = x_start;
//		uint16_t y = y_start;
//    while(*str){
//        uint8_t step = utf8_next(str, &cp);
//        if(!step) break;
//        str += step;

//        if(cp < 0x80){ // ASCII
//            LCD_ShowChar(x,y,color,WHITE,(char)cp,16,0);
//            x += 8;
//        } else {
//            uint8_t qu, wei;
//						if(!unicode_to_gb2312(cp, &qu, &wei)) {
//								printf("No GB2312 mapping for U+%04X\n", cp);
//						}
//            if(unicode_to_gb2312(cp,&qu,&wei)){
//                LCD_DrawHZK16(fp_hzk,qu,wei,x,y,color);
//            }
//            x += 16;
//        }
//			 if(x > x_limit){y+=16;x = x_start;}
//			 if(y > y_limit){;}
//    }
//}


