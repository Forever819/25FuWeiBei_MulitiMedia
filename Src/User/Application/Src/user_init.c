#include "user_init.h"
#include "fm33fk5xx_fl.h"

void ClockInit(uint32_t clock)
{
    FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_2CYCLE);
    
//    switch (clock)
//    {
//        case SYSCLK_RCHF_PLL64M:
//            // 初始化时钟：启用PLL，以64M主频运行
//            FL_RCC_PLL_SetClockSource(FL_RCC_PLL_CLK_SOURCE_RCHF);
//            FL_RCC_PLL_SetPrescaler(FL_RCC_PLL_PSC_DIV8);
//            FL_RCC_PLL_WriteMultiplier(64 - 1);
//            FL_RCC_PLL_SetOutputMultiplier(FL_RCC_PLL_OUTPUT_X1);
//            FL_RCC_PLL_Enable();
//            while (!FL_RCC_IsActiveFlag_PLLReady());

//            FL_RCC_SetSystemClockSource(FL_RCC_SYSTEM_CLK_SOURCE_PLL);
//            break;
//        
//        default:
//            break;
//    }
}


void FoutInit(void)
{
    FL_GPIO_InitTypeDef gpioInitStruct = {0};
    
    gpioInitStruct.pin = FL_GPIO_PIN_11;
    gpioInitStruct.mode = FL_GPIO_MODE_DIGITAL;
    gpioInitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    gpioInitStruct.pull = FL_DISABLE;
    FL_GPIO_Init(GPIOD, &gpioInitStruct);
    
    FL_GPIO_SetFOUT0(GPIO, FL_GPIO_FOUT0_SELECT_AHBCLK_DIV64);
}
