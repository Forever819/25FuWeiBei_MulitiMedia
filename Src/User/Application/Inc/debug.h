#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

#define UART_GPIO   GPIOA
#define UART_PIN    FL_GPIO_PIN_13|FL_GPIO_PIN_14

//#define LED0_GPIO   GPIOC
//#define LED0_PIN    FL_GPIO_PIN_0

#define FM_DEBUG    0

#if FM_DEBUG
    #define DEBUG_INIT()        DebugInit()
    #define DEBUG_DEINIT()      DebugDeInit()
    #define DEBUG_PRINT         DebugPrintf
    
    #define LED0_ON()           FL_GPIO_ResetOutputPin(LED0_GPIO, LED0_PIN)
    #define LED0_OFF()          FL_GPIO_SetOutputPin(LED0_GPIO, LED0_PIN)
    #define LED0_TOG()          FL_GPIO_ToggleOutputPin(LED0_GPIO, LED0_PIN)
#else
//    #define DEBUG_INIT(CLK)
//    #define DEBUG_DEINIT()
//    #define DEBUG_PRINT(format, ...)   
//    
//    #define LED0_ON() 
//    #define LED0_OFF()
//    #define LED0_TOG()
#endif

extern void DebugInit(void);
extern void DebugDeInit(void);
extern int32_t DebugPutchar(int32_t ch);
extern int32_t DebugPrintf(char *format, ...);

#endif
