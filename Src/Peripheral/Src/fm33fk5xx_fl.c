/**
 ****************************************************************************************************
 * @file    fm33fk5xx_fl.c
 * @author  FMSH Application Team
 * @brief   Source file of FL Driver Library
 ****************************************************************************************************
 * @attention
 *
 * Copyright (c) [2021] [Fudan Microelectronics]
 * THIS SOFTWARE is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PSL v2 for more details.
 *
 ****************************************************************************************************
 */

/* Includes ----------------------------------------------------------------------------------------*/
#include "fm33fk5xx_fl.h"

/** @addtogroup FL_EF_DELAY
 * @{
 */

/**
 * @brief  Initialize the timer(default is Systick) used as delay timer.
 * @note   The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  None
 * @retval None
 */
__WEAK void FL_DelayInit(void)
{
  FL_GPTIM_InitTypeDef TimerBaseInitStruct;

  TimerBaseInitStruct.prescaler = 72 - 1;
  TimerBaseInitStruct.counterMode = FL_GPTIM_COUNTER_DIR_DOWN;
  TimerBaseInitStruct.autoReload = 1 - 1;
  TimerBaseInitStruct.autoReloadState = FL_DISABLE;
  TimerBaseInitStruct.clockDivision = FL_GPTIM_CLK_DIVISION_DIV1;
  FL_GPTIM_Init(GPTIM1, &TimerBaseInitStruct);
}

/**
 * @brief  Provide block delay in microseconds.
 * @note   The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  count   specifies the delay count in microseconds.
 * @retval None
 */
__WEAK void FL_DelayUs(uint32_t count)
{
  count = 1 * count;
  count = count > 65535 ? 65535 : count;
  FL_GPTIM_WriteCounter(GPTIM1, count - 1);
  FL_GPTIM_Enable(GPTIM1);
  while (FL_GPTIM_ReadCounter(GPTIM1) != 0)
  {
  }
  FL_GPTIM_Disable(GPTIM1);
}

/**
 * @brief  Provide blocking delay in milliseconds.
 * @note   The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  count   specifies the delay count in milliseconds.
 * @retval None
 */
__WEAK void FL_DelayMs(uint32_t count)
{
  uint32_t times;
  for (times = 0; times < count; times++)
  {
    FL_DelayUs(1000);
  }
}

/**
 * @brief  Provide no-blocking delay initialization in microseconds.
 * @note   Should be follow By while(!FL_DelayEnd()){ ** user code ** } immediately.
 *         The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  count   specifies the delay count in microseconds.
 * @retval None
 */
__WEAK void FL_DelayUsStart(uint32_t count)
{
  count = FL_DELAY_US * count;
  count = count > 16777216 ? 16777216 : count;
  SysTick->LOAD = count - 1;
  SysTick->VAL = 0;
}

/**
 * @brief  Provide no-blocking delay initialization in milliseconds.
 * @note   Should be followed By while(!FL_DelayEnd()){ ** user code ** }.
 *         The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  count   specifies the delay count in milliseconds.
 * @retval None
 */
__WEAK void FL_DelayMsStart(uint32_t count)
{
  FL_DelayUsStart(1000 * count);
}

/**
 * @brief  Showing if the no-blocking delay has ended.
 * @note   Should be used with FL_DelayMs/UsStart() function.
 *         The function is declared as __WEAK to be overwritten in case of other
 *         implementation in user file.
 * @param  count   specifies the delay count in milliseconds.
 * @retval true  - delay has ended
 *         false - delay is in progress
 */
__WEAK bool FL_DelayEnd(void)
{
  return (((SysTick->CTRL >> 16u) & 0x1u) == 0x1u);
}

/**
 * @}
 */

/** @addtogroup FL_EF_DELAY
 * @{
 */

void FL_Init(void)
{
  /* Init delay support function */
  FL_DelayInit();
  FL_IWDT_SetPeriod(IWDT, FL_IWDT_PERIOD_16000MS);
}

/**
 * @}
 */

/** @addtogroup FL_EF_NVIC
 * @{
 */

/**
 * @brief  Configure NVIC for specified Interrupt.
 * @param  configStruct    NVIC configuration.
 * @param  irq             Interrupt number.
 * @retval None
 */
void FL_NVIC_Init(FL_NVIC_ConfigTypeDef *configStruct, IRQn_Type irq)
{
  /* Check parameter */
  if (configStruct != NULL)
  {
    if (configStruct->preemptPriority > 8)
    {
      configStruct->preemptPriority = 8;
    }
    NVIC_DisableIRQ(irq);
    NVIC_SetPriority(irq, configStruct->preemptPriority);
    NVIC_EnableIRQ(irq);
  }
}

/**
 * @}
 */

/********************** (C) COPYRIGHT Fudan Microelectronics **** END OF FILE ***********************/
