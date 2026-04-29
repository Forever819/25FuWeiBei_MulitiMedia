/*
 * @Author: Kun
 * @Date: 2025-06-30 22:05:05
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-08-06 17:02:47
 * @FilePath: \MusicPlayerVer2.3\APP\main.h
 * @Description:
 *
 */
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/

// standard c include
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
// HAL include
#include "HAL_UART.h"
#include "HAL_Timer.h"
// Driver include
#include "LED.h"
#include "Key.h"
#include "LCD.h"
#include "Touch.h"
#include "PAM8403.h"
// Middleware include
#include "ff.h"
#include "mf_config.h"

// APP include
#include "myfatfs.h"
#include "GUI_APP.h"
#include "WAV.h"

//
typedef struct
{
	uint32_t start_cycle;
	uint32_t end_cycle;
	uint32_t cycles;
} DWT_CYCLE;
extern DWT_CYCLE myDWT;

typedef struct
{
	uint32_t cnt;
	uint8_t flag;
} Task_timer;

void Scan_Handler(void);
void Error_Handler(void);

#if defined(USE_FULL_ASSERT)
#include "fm33_assert.h"
#endif /* USE_FULL_ASSERT */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
