#include "SGMUX.h"

void SGMUX_Init(void)
{

    FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.pin = FL_GPIO_PIN_3|FL_GPIO_PIN_4;
    GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    (void)FL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

void SGMUX_DAC_OUTPUT(void)
{
    FL_GPIO_SetOutputPin(GPIOD, FL_GPIO_PIN_3);
    FL_GPIO_SetOutputPin(GPIOD, FL_GPIO_PIN_4);
}

void SGMUX_ES8388_OUTPUT(void)
{
    FL_GPIO_ResetOutputPin(GPIOD, FL_GPIO_PIN_3);
    FL_GPIO_ResetOutputPin(GPIOD, FL_GPIO_PIN_4);    
}