#include "LED.h"
#include "HAL_Timer.h"

static uint8_t LED0_Blink_EN = 0;
static uint32_t LED0_Blink_ON_Period = 100;
static uint32_t LED0_Blink_OFF_Period = 100;

static uint8_t LED1_Blink_EN = 0;
static uint32_t LED1_Blink_ON_Period = 100;
static uint32_t LED1_Blink_OFF_Period = 100;

void LED_Init(void)
{
  FL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  FL_GPIO_SetOutputPin(LED0_GPIO, LED0_PIN);
  FL_GPIO_SetOutputPin(LED1_GPIO, LED1_PIN);
  // LED0
  GPIO_InitStruct.pin = LED0_PIN;
  GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
  GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
  GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
  GPIO_InitStruct.analogSwitch = FL_DISABLE;
  GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
  (void)FL_GPIO_Init(LED0_GPIO, &GPIO_InitStruct);

  GPIO_InitStruct.pin = LED1_PIN;
  (void)FL_GPIO_Init(LED1_GPIO, &GPIO_InitStruct);
}

void LED0_Blink_Start(uint32_t ON_period, uint32_t OFF_period)
{
  LED0_Blink_EN = 1;
  LED0_Blink_ON_Period = ON_period;
  LED0_Blink_OFF_Period = OFF_period;
}

void LED0_Blink_Stop(void)
{
  LED0_Blink_EN = 0;
}

void LED1_Blink_Start(uint32_t ON_period, uint32_t OFF_period)
{
  LED1_Blink_EN = 1;
  LED1_Blink_ON_Period = ON_period;
  LED1_Blink_OFF_Period = OFF_period;
}

void LED1_Blink_Stop(void)
{
  LED1_Blink_EN = 0;
}


void LED_Handler(void)
{
  if (LED0_Blink_EN)
  {
    static uint32_t t0 = 0;
    static uint8_t flag = 0;
    if (flag)
    {
      if (HAL_GetTick() - t0 > LED0_Blink_ON_Period)
      {
        t0 = HAL_GetTick();
        LED0_OFF();
        flag = 0;
      }
    }
    else
    {
      if (HAL_GetTick() - t0 > LED0_Blink_OFF_Period)
      {
        t0 = HAL_GetTick();
        LED0_ON();
        flag = 1;
      }
    }
  }
	else if(LED1_Blink_EN)
	{
    static uint32_t t0 = 0;
    static uint8_t flag = 0;
    if (flag)
    {
      if (HAL_GetTick() - t0 > LED1_Blink_ON_Period)
      {
        t0 = HAL_GetTick();
        LED1_OFF();
        flag = 0;
      }
    }
    else
    {
      if (HAL_GetTick() - t0 > LED1_Blink_OFF_Period)
      {
        t0 = HAL_GetTick();
        LED1_ON();
        flag = 1;
      }
    }	
	}
}
