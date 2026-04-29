#include "HAL_DAC.h"

void HAL_DAC_Init(void)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

    FL_DAC_InitTypeDef DAC_InitStruct = {0};

    //Switch Mode
    GPIO_InitStruct.pin = FL_GPIO_PIN_5;                      /*配置GPIO引脚*/
    GPIO_InitStruct.mode = FL_GPIO_MODE_ANALOG;               /*配置GPIO功能模式*/
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3; /*配置GPIO驱动能力*/
    GPIO_InitStruct.analogSwitch = FL_DISABLE;                /*配置GPIO模拟开关功能*/
    (void)FL_GPIO_Init(GPIOF, &GPIO_InitStruct);              /*GPIO初始化*/


    //Buffer Mode
//    GPIO_InitStruct.pin = FL_GPIO_PIN_11;                     /*配置GPIO引脚*/
//    GPIO_InitStruct.mode = FL_GPIO_MODE_ANALOG;               /*配置GPIO功能模式*/
//    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3; /*配置GPIO驱动能力*/
//    GPIO_InitStruct.analogSwitch = FL_DISABLE;                /*配置GPIO模拟开关功能*/
//    (void)FL_GPIO_Init(GPIOD, &GPIO_InitStruct);              /*GPIO初始化*/
//    DAC_InitStruct.bufferMode = FL_ENABLE;                    /*DACbuffer输出禁止*/
		
//    DAC_InitStruct.switchMode = FL_DISABLE;                   /*DAC输出开关使能*/

    // out1需使能switch out2需使能buffer
    DAC_InitStruct.bufferMode = FL_DISABLE;                   /*DACbuffer输出禁止r*/
    DAC_InitStruct.switchMode = FL_ENABLE;                    /*DAC输出开关使能*/		
    DAC_InitStruct.triggerMode = FL_ENABLE;             /*DAC触发模式禁止*/
    DAC_InitStruct.sampleMode = FL_DISABLE;              /*DAC采样保持模式禁止*/
    DAC_InitStruct.triggerSource = FL_DAC_TRGI_BSTIM16; /*DAC设置触发源BSTIM16*/

    (void)FL_DAC_Init(DAC0, &DAC_InitStruct); /*DAC初始化*/
}

void HAL_DAC_Stop(void)
{
    FL_DAC_Disable(DAC0); /*禁用DAC*/
}