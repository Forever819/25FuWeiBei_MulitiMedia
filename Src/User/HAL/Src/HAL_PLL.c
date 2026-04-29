#include "HAL_PLL.h"

#define PLL_TIMEOUT      0xFFFFFFFFU
#define XTHF_TIMEOUT     0xFFFFFFFFU

uint32_t SYSCLKSELErrorState = 0;

void HFDET_SCSE_IRQHandler(void)
{
    uint32_t SYSCLKSELErrorIT = 0;
    uint32_t SYSCLKSELErrorFlag = 0;
    uint32_t HFDET_IT = 0;
    uint32_t HFDET_IF = 0;

    SYSCLKSELErrorIT = FL_CMU_IsEnabledIT_SYSCKEWrong();
    SYSCLKSELErrorFlag = FL_CMU_IsActiveFlag_SYSCSEWrong();

    HFDET_IT = FL_CMU_IsEnabledIT_XTHFFail();
    HFDET_IF = FL_CMU_IsActiveFlag_XTHFFail();

    //时钟选择中断处理
    if((SYSCLKSELErrorIT == 0x01UL)
            && (SYSCLKSELErrorFlag == 0x01UL))
    {
        FL_CMU_ClearFlag_SYSCSEWrong();                    //清除标志

        SYSCLKSELErrorState = 1;
    }

    //停振检测中断处理
    if((HFDET_IT == 0x01UL)
            && (HFDET_IF == 0x01UL))
    {
		FL_CMU_DisableIT_XTHFFail();
    FL_CMU_ClearFlag_XTHFFail();                      //清除标志

        /*停振后客户程序处理*/
    }
}

/**
  * @brief
  * @rmtoll   PLLCR    OSEL    LL_RCC_GetPLLDigitalDomainOutput
  * @param    Source This parameter can be one of the following values:
  *           @arg @ref FL_RCC_PLL_CLK_SOURCE_RCHF
  *           @arg @ref FL_RCC_PLL_CLK_SOURCE_XTHF
  * @param    PLL_R 锁相环的参考时钟需要预分频至1M，再进行PLL倍频 This parameter can be one of the following values:
  *           @arg @ref FL_RCC_PLL_PSC_DIV1
  *           @arg @ref FL_RCC_PLL_PSC_DIV2
  *           @arg @ref FL_RCC_PLL_PSC_DIV4
  *           @arg @ref FL_RCC_PLL_PSC_DIV8
  *           @arg @ref FL_RCC_PLL_PSC_DIV12
  *           @arg @ref FL_RCC_PLL_PSC_DIV16
  *           @arg @ref FL_RCC_PLL_PSC_DIV24
  *           @arg @ref FL_RCC_PLL_PSC_DIV32
  * @retval   None
  */
void RCC_PLL_ConfigDomain_SYS(uint32_t Source, uint32_t PLL_R, uint32_t PLL_DB)
{
    MODIFY_REG(CMU->PLLCR, CMU_PLLCR_DB_Msk | CMU_PLLCR_REFPRSC_Msk | CMU_PLLCR_INSEL_Msk,
               ((PLL_DB - 1) << CMU_PLLCR_DB_Pos) | PLL_R | Source);
}

void RCHFInit(uint32_t RCHFclock)
{
    switch(RCHFclock) 
    {
        case FL_CMU_RCHF_FREQUENCY_8MHZ:
            FL_CMU_RCHF_WriteTrimValue(RCHF8M_TRIM);
            break;

        case FL_CMU_RCHF_FREQUENCY_16MHZ:
            FL_CMU_RCHF_WriteTrimValue(RCHF16M_TRIM);
            break;

        case FL_CMU_RCHF_FREQUENCY_24MHZ:
            FL_CMU_RCHF_WriteTrimValue(RCHF24M_TRIM);
            break;

        case FL_CMU_RCHF_FREQUENCY_32MHZ:
            FL_CMU_RCHF_WriteTrimValue(RCHF32M_TRIM);
            break;

        default:
            FL_CMU_RCHF_WriteTrimValue(RCHF8M_TRIM);
            break;
    }

    FL_CMU_RCHF_SetFrequency(RCHFclock);
}
/**
  * @brief  选择内部RCHF作为锁相环的参考时钟
  *
  * @note   锁相环的参考时钟需要预分频至1M，再进行PLL倍频
  * @param  rchf  RCHF参考时钟选择    This parameter can be one of the following values:
  *           @arg @ref FL_RCC_RCHF_FREQUENCY_8MHZ
  *           @arg @ref FL_RCC_RCHF_FREQUENCY_16MHZ
  *           @arg @ref FL_RCC_RCHF_FREQUENCY_24MHZ
  *           @arg @ref FL_RCC_RCHF_FREQUENCY_32MHZ
  * @param  clock PLL倍频输出频率
  * @note   输出时钟频率为1M*（clock+1），最高输出频率可达80M
  * @retval none
  */
uint32_t SelRCHFToPLL(uint32_t rchf, uint32_t PLLclock)
{
    FL_NVIC_ConfigTypeDef    InterruptConfigStruct;

    uint32_t counter = 0;
    uint32_t readystatus = 0;
    uint32_t PLLdiv = FL_CMU_PLL_PSC_DIV8;

    if(PLLclock > 80)
    {
        return 1;    //超出PLL倍频最高范围
    }
    else
    {

        RCHFInit(rchf);

        FL_CMU_ClearFlag_SYSCSEWrong();                  //清除时钟选择错误标志
        FL_CMU_EnableIT_SYSCKEWrong();                   //使能时钟选择错误中断

        InterruptConfigStruct.preemptPriority = 0x00;
        FL_NVIC_Init(&InterruptConfigStruct, HFDET_SCSE_IRQn);    //系统时钟选择错误中断

        switch(rchf)
        {
            case FL_CMU_RCHF_FREQUENCY_16MHZ:
                PLLdiv = FL_CMU_PLL_PSC_DIV16;
                break;

            case FL_CMU_RCHF_FREQUENCY_24MHZ:
                PLLdiv = FL_CMU_PLL_PSC_DIV24;
                break;

            case FL_CMU_RCHF_FREQUENCY_32MHZ:
                PLLdiv = FL_CMU_PLL_PSC_DIV32;
                break;

            default:
                PLLdiv = FL_CMU_PLL_PSC_DIV8;
                break;
        }
        RCC_PLL_ConfigDomain_SYS(FL_CMU_PLL_CLK_SOURCE_RCHF, PLLdiv, PLLclock);
        FL_CMU_PLL_Enable();
        do
        {
            readystatus = FL_CMU_IsActiveFlag_PLLReady();
            counter++;

            if((counter % 100) == 0)
            {
                FL_IWDT_ReloadCounter(IWDT);  //清狗
            }
        } while((readystatus != 0x1U) && (counter != PLL_TIMEOUT));

        FL_CMU_SetAHBPrescaler(FL_CMU_AHBCLK_PSC_DIV1);
        FL_CMU_SetAPB1Prescaler(FL_CMU_APB1CLK_PSC_DIV1);
        FL_CMU_SetAPB2Prescaler(FL_CMU_APB1CLK_PSC_DIV1);

        if(PLLclock <= 24)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_0CYCLE);      //  CODE Flash读等待周期配置 0 wait cycle
        }
        else if(PLLclock <= 48)    //(clock > 24) && (clock <= 48)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_1CYCLE);      //  CODE Flash读等待周期配置 1 wait cycle
        }
        else if(PLLclock <= 72)    //(clock > 48) && (clock <= 72)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_2CYCLE);      //  CODE Flash读等待周期配置 2 wait cycle
        }
        else    //(clock > 72) && (clock <= 96)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_3CYCLE);      //  CODE Flash读等待周期配置 3 wait cycle
        }
        
        FL_CMU_SetSystemClockSource(FL_CMU_SYSTEM_CLK_SOURCE_PLL);
    }

    SystemCoreClockUpdate();

    return 0;
}


void XTHFInit(void)
{
    uint32_t counter = 0;
    uint32_t readystatus = 0;

    FL_GPIO_InitTypeDef gpioInitStruction;
    FL_NVIC_ConfigTypeDef    InterruptConfigStruct;

    //PA8,PA9配置成模拟功能，外接XTHF
    gpioInitStruction.pin           = FL_GPIO_PIN_8 | FL_GPIO_PIN_9;
    gpioInitStruction.mode          = FL_GPIO_MODE_ANALOG;
    gpioInitStruction.outputType    = FL_GPIO_OUTPUT_PUSHPULL;
    gpioInitStruction.pull          = FL_GPIO_BOTH_DISABLE;
    gpioInitStruction.remapPin      = FL_GPIO_PINREMAP_FUNCTON1;
    gpioInitStruction.analogSwitch  = FL_DISABLE;
    gpioInitStruction.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    (void)FL_GPIO_Init(GPIOA, &gpioInitStruction);

    FL_CMU_XTHF_WriteDriverStrength(0x0AU);
    FL_CMU_XTHF_SetStartWaitTime(FL_CMU_XTHF_START_WAIT_CYCLE_16384);
    FL_CMU_XTHF_Enable();
    do
    {
        readystatus = FL_CMU_XTHF_IsReady();
        counter++;

        if((counter % 100) == 0)
        {
            FL_IWDT_ReloadCounter(IWDT);  //清狗
        }
    } while((readystatus != 0x1U) && (counter != XTHF_TIMEOUT));     //等待XTHF建立

    FL_CMU_ClearFlag_XTHFFail();      //清除高频晶体停振检测标志
    FL_CMU_EnableIT_XTHFFail();       //使能高频检测报警中断

    InterruptConfigStruct.preemptPriority = 0x00;
    FL_NVIC_Init(&InterruptConfigStruct, HFDET_SCSE_IRQn);    //系统时钟选择错误中断

}
/**
  * @brief  选择外部XTHF作为锁相环的参考时钟
  *
  * @param  clock PLL倍频输出频率
  * @note   输出时钟频率为1M*（clock+1），最高输出频率可达80M
  * @retval none
  */
uint32_t SelXTHFToPLL(uint32_t psc, uint32_t PLLclock)
{
    FL_NVIC_ConfigTypeDef    InterruptConfigStruct;
    uint32_t counter = 0;
    uint32_t readystatus = 0;

    if(PLLclock > 80)
    {
        return 1;    //超出PLL倍频最高范围
    }

    else
    {
        XTHFInit();  //xthf配置

        FL_CMU_ClearFlag_SYSCSEWrong();                  //清除时钟选择错误标志
        FL_CMU_EnableIT_SYSCKEWrong();                   //使能时钟选择错误中断

        InterruptConfigStruct.preemptPriority = 0x00;
        FL_NVIC_Init(&InterruptConfigStruct, HFDET_SCSE_IRQn);    //系统时钟选择错误中断

        RCC_PLL_ConfigDomain_SYS(FL_CMU_PLL_CLK_SOURCE_XTHF, psc, PLLclock);

        FL_CMU_PLL_Enable();     //使能PLL

        do
        {
            readystatus = FL_CMU_IsActiveFlag_PLLReady();
            counter++;

            if((counter % 100) == 0)
            {
                FL_IWDT_ReloadCounter(IWDT);  //清狗
            }
        } while((readystatus != 0x1U) && (counter != PLL_TIMEOUT));     //等待PLL建立

        FL_CMU_SetAHBPrescaler(FL_CMU_AHBCLK_PSC_DIV1);
        FL_CMU_SetAPB1Prescaler(FL_CMU_APB1CLK_PSC_DIV1);
        FL_CMU_SetAPB2Prescaler(FL_CMU_APB1CLK_PSC_DIV1);

        if(PLLclock <= 24)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_0CYCLE);      //  CODE Flash读等待周期配置 0 wait cycle
        }
        else if(PLLclock <= 48)    //(clock > 24) && (clock <= 48)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_1CYCLE);      //  CODE Flash读等待周期配置 1 wait cycle
        }
        else if(PLLclock <= 72)    //(clock > 48) && (clock <= 72)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_2CYCLE);      //  CODE Flash读等待周期配置 2 wait cycle
        }
        else    //(clock > 72) && (clock <= 96)
        {
            FL_FLASH_SetReadWait(FLASH, FL_FLASH_READ_WAIT_3CYCLE);      //  CODE Flash读等待周期配置 3 wait cycle
        }
        
        FL_CMU_SetSystemClockSource(FL_CMU_SYSTEM_CLK_SOURCE_PLL);
    }

    SystemCoreClockUpdate();
    return 0;
}

