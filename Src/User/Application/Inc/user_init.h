#ifndef __USER_INIT_H__
#define __USER_INIT_H__

#include "main.h"
#include <stdio.h>

#define SYSCLK_RCHF8M           0
#define SYSCLK_RCHF16M          1
#define SYSCLK_RCHF24M          2
#define SYSCLK_RCHF_PLL64M      3

void ClockInit(uint32_t clock);
void FoutInit(void);

#endif
