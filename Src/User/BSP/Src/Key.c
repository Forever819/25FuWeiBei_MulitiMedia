#include "Key.h"
#define KEY_LONG_CNT     450    
#define KEY_SHORT_CNT    100     
#define DOUBLE_CLICK_GAP 200    //单位 扫描周期
Key_Handle Key1 = {
    .KEY_PORT = GPIOC,
    .KEY_PIN = FL_GPIO_PIN_12,
    .KEY_ACTIVE_LEVEL = 0,
};
Key_Handle Key2 = {
    .KEY_PORT = GPIOC,
    .KEY_PIN = FL_GPIO_PIN_13,
    .KEY_ACTIVE_LEVEL = 0,
};
Key_Handle Key3 = {
    .KEY_PORT = GPIOC,
    .KEY_PIN = FL_GPIO_PIN_14,
    .KEY_ACTIVE_LEVEL = 0,
};
Key_Handle Key4 = {
    .KEY_PORT = GPIOC,
    .KEY_PIN = FL_GPIO_PIN_15,
    .KEY_ACTIVE_LEVEL = 0,
};

static void Key_GPIO_Init(void)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.pin = Key1.KEY_PIN;
    GPIO_InitStruct.mode = FL_GPIO_MODE_INPUT;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    (void)FL_GPIO_Init(Key1.KEY_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.pin = Key2.KEY_PIN;
    (void)FL_GPIO_Init(Key2.KEY_PORT, &GPIO_InitStruct);

   GPIO_InitStruct.pin = Key3.KEY_PIN;
   (void)FL_GPIO_Init(Key3.KEY_PORT, &GPIO_InitStruct);

   GPIO_InitStruct.pin = Key4.KEY_PIN;
   (void)FL_GPIO_Init(Key4.KEY_PORT, &GPIO_InitStruct);
}

void Key_Init(void)
{
    Key_GPIO_Init();
}

void Key_Scan(Key_Handle *key)
{
    if (((FL_GPIO_ReadInputPort(key->KEY_PORT) & key->KEY_PIN) ? 1 : 0) == key->KEY_ACTIVE_LEVEL) // 按下
    {
        if (key->KEY_CNT < 255)
            key->KEY_CNT++;

        if (key->KEY_CNT == KEY_LONG_CNT)
        {
            key->KEY_STATE = KEY_LONG_PRESSED;
            key->flag_long_pressed = 1;
//            key->KEY_CNT = 0;     // 为了重复长按
            key->double_wait = 0; // 长按不参与双击
        }
        else if (key->KEY_CNT == KEY_SHORT_CNT)
        {
            key->KEY_STATE = KEY_PRESSED;
            // 不立刻判断短按，等松开
        }
    }
    else // 松开
    {
        if (key->KEY_STATE == KEY_PRESSED && key->KEY_CNT >= KEY_SHORT_CNT && key->KEY_CNT < KEY_LONG_CNT)
        {
            if (key->double_wait == 0)
            {
                key->double_wait = 1;
                key->double_timer = 0;
            }
            else
            {
                if (key->double_timer < DOUBLE_CLICK_GAP)
                {
                    key->flag_double_pressed = 1; // 确认双击
                    key->double_wait = 0;
                }
                else
                {
                    key->double_wait = 1; // 超时，再重新等
                    key->double_timer = 0;
                }
            }
        }

        key->KEY_CNT = 0;
        key->KEY_STATE = KEY_RELEASED;
    }

    // 如果正在等待第二次点击，更新定时器
    if (key->double_wait)
    {
        if (++key->double_timer > DOUBLE_CLICK_GAP)
        {
            key->double_wait = 0; // 超时取消
            key->flag_short_pressed = 1;
        }
    }
}

__attribute__((weak)) void Key_Handler(void)
{
    Key_Scan(&Key1);
    Key_Scan(&Key2);
    Key_Scan(&Key3);
    Key_Scan(&Key4);
}
