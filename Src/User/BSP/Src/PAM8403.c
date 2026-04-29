#include "PAM8403.h"

void PAM8403_Init(void)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.pin = FL_GPIO_PIN_6;
    GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    (void)FL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    FL_GPIO_ResetOutputPin(GPIOA, FL_GPIO_PIN_6); // Mute
}

void PMA8403_Mute(FL_FunState state)
{
    if(state == FL_DISABLE)
    {
        FL_GPIO_SetOutputPin(GPIOA, FL_GPIO_PIN_6);
    }
    else
    {
        FL_GPIO_ResetOutputPin(GPIOA, FL_GPIO_PIN_6);
    }
}