#include "fm33fk5xx_fl.h"

void GPTIM0_Init(uint16_t prescaler,uint16_t autoreload);
void BSTIM16_Init(void);

uint8_t HAL_BSTIM16_SetSampleFreq(uint32_t sample_freq);
uint32_t HAL_GetTick(void);
void SysTick_Init_IRQ(void);

