#ifndef __KEY_H
#define __KEY_H
//ver1.1
#include "fm33fk5xx_fl.h"

#define KEY_LONG_CNT     45    
#define KEY_SHORT_CNT    10     
#define DOUBLE_CLICK_GAP 20    //单位 扫描周期

typedef enum
{
    KEY_PRESSED,
    KEY_RELEASED,
    KEY_LONG_PRESSED,
} Key_State;

typedef struct
{
    GPIO_Type *KEY_PORT;
    uint32_t KEY_PIN;
    uint8_t KEY_ACTIVE_LEVEL;
    uint8_t KEY_CNT;
    Key_State KEY_STATE;

    uint8_t flag_short_pressed;
    uint8_t flag_long_pressed;
    uint8_t flag_double_pressed;

    uint8_t double_wait;      // 是否等待第二次点击
    uint16_t double_timer;    // 用于计时间隔
} Key_Handle;

extern Key_Handle Key1, Key2, Key3, Key4;
void Key_Init(void);
void Key_Scan(Key_Handle *key);
void Key_Handler(void);
#endif // !__KEY_H
