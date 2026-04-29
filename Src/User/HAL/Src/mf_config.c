/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : mf_config.c
 * @brief          : MCU FUNCTION CONFIG
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2019 FMSH.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by FMSH under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "mf_config.h"
#include "HAL_PLL.h"
#include "fm33fk5xx_fl_cmu.h"
/* Private function prototypes -----------------------------------------------*/
/**
 * @brief  The application entry point.
 * @retval int
 */
void MF_Clock_Init(void)
{
	SelXTHFToPLL(FL_CMU_PLL_PSC_DIV8, 80); // XTHF 8MHz / DIV8 → 1MHz × 72 = 72MHz  (PLLclock=72)
	// SelRCHFToPLL(FL_CMU_RCHF_FREQUENCY_32MHZ,80);
}

void MF_Config_Init(void)
{
  /*FUNCTION CALL*/
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN Assert_Failed */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END Assert_Failed */
}




#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT FMSH *****END OF FILE****/
