#include "HAL_Timer.h"
uint32_t ticks = 0;
#if 1
#define SYSTICK_LOAD_VAL (SystemCoreClock / 1000 - 1)  // 1ms 重载值


void SysTick_Init_IRQ(void)
{
    SysTick->LOAD = SYSTICK_LOAD_VAL;  // 设置重载值，1ms 计数周期
    SysTick->VAL = 0;                  // 清空当前计数器
    SysTick->CTRL = 0
                  | (1 << 2)          // CLKSOURCE = 1，核心时钟
                  | (1 << 1)          // TICKINT = 1，允许中断
                  | (1 << 0);         // ENABLE = 1，启动计数器
}

void SysTick_Handler(void)
{
    ticks++;
}
uint32_t HAL_GetTick(void)
{
    return ticks;
}

#else
#warning USING FreeRTOS TickHook
void vApplicationTickHook( void )
{
 ticks++;
}
uint32_t HAL_GetTick(void)
{
    return ticks;
}
#endif



void GPTIM0_Init(uint16_t prescaler, uint16_t autoreload)
{
    FL_GPTIM_InitTypeDef TimerBaseInitStruct;

    TimerBaseInitStruct.prescaler = prescaler;
    TimerBaseInitStruct.counterMode = FL_GPTIM_COUNTER_DIR_DOWN;
    TimerBaseInitStruct.autoReload = autoreload;
    TimerBaseInitStruct.autoReloadState = FL_DISABLE;
    TimerBaseInitStruct.clockDivision = FL_GPTIM_CLK_DIVISION_DIV1;
    FL_GPTIM_Init(GPTIM0, &TimerBaseInitStruct);

    FL_GPTIM_EnableIT_Update(GPTIM0);

    FL_NVIC_ConfigTypeDef InterruptConfigStruct;
    InterruptConfigStruct.preemptPriority = 5U;
    FL_NVIC_Init(&InterruptConfigStruct, GPTIM0_IRQn);

    FL_GPTIM_Enable(GPTIM0);
}


// void GPTIM0_IRQHandler(void)
//{
//		FL_GPTIM_ClearFlag_Update(GPTIM0);
//		FL_IWDT_ReloadCounter(IWDT);
// }

void BSTIM16_Init(void)
{

    FL_BSTIM16_DeInit(BSTIM16); // 复位BSTIM16

    FL_BSTIM16_InitTypeDef TimerBase_InitStruct = {0};

    TimerBase_InitStruct.prescaler = 80 - 1;
    TimerBase_InitStruct.autoReload = 1000 - 1;
    TimerBase_InitStruct.autoReloadState = FL_DISABLE;
    TimerBase_InitStruct.clockSource = FL_CMU_BSTIM16_CLK_SOURCE_APBCLK;

    FL_BSTIM16_Init(BSTIM16, &TimerBase_InitStruct);
    FL_BSTIM16_SetTriggerOutput(BSTIM16, FL_BSTIM16_TRGO_UPDATE);

    // FL_BSTIM16_EnableIT_Update(BSTIM16);
    // NVIC_EnableIRQ(BSTIM16_IRQn);
}

uint8_t HAL_BSTIM16_SetSampleFreq(uint32_t sample_freq)
{
    FL_BSTIM16_Disable(BSTIM16);         // 禁止计数器
    switch (sample_freq)
    {
    case 32000: // 32kHz
        FL_BSTIM16_WritePrescaler(BSTIM16, SystemCoreClock/2/(32000 - 1));
        FL_BSTIM16_WriteAutoReload(BSTIM16, 2 - 1);
        return 0;
    case 44100: // 44.1kHz
        FL_BSTIM16_WritePrescaler(BSTIM16, SystemCoreClock/2/(44100 - 1));
        FL_BSTIM16_WriteAutoReload(BSTIM16, 2 - 1);
        return 0;
    case 48000: // 48kHz
        FL_BSTIM16_WritePrescaler(BSTIM16, SystemCoreClock/2/(48000 - 1));
        FL_BSTIM16_WriteAutoReload(BSTIM16, 2 - 1);
        return 0;
    case 96000: // 96kHz
        FL_BSTIM16_WritePrescaler(BSTIM16, SystemCoreClock/2/(96000 - 1));
        FL_BSTIM16_WriteAutoReload(BSTIM16, 2 - 1);
        return 0;
    case 192000: // 192kHz
        FL_BSTIM16_WritePrescaler(BSTIM16, SystemCoreClock/2/(192000 - 1));
        FL_BSTIM16_WriteAutoReload(BSTIM16, 2 - 1);
        return 0;
    default:
        printf("AudioFreq:%d is not supported\r\n", sample_freq);
        return 1; // 不支持的采样率
    }
}

// void BSTIM16_IRQHandler(void)
// {
//     if (FL_BSTIM16_IsActiveFlag_Update(BSTIM16))
//     {
//         FL_BSTIM16_ClearFlag_Update(BSTIM16);
//         LED0_TOG();
//     }
//     else
//     {
//         printf("BSTIM16中断错误\r\n");
//     }
// }