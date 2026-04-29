#include "fm33fk5xx_fl.h"

#define LED0_GPIO   GPIOC
#define LED0_PIN    FL_GPIO_PIN_9

#define LED0_ON()   FL_GPIO_ResetOutputPin(LED0_GPIO, LED0_PIN)
#define LED0_OFF()  FL_GPIO_SetOutputPin(LED0_GPIO, LED0_PIN)
#define LED0_TOG()  FL_GPIO_ToggleOutputPin(LED0_GPIO, LED0_PIN)

#define LED1_GPIO   GPIOC
#define LED1_PIN    FL_GPIO_PIN_10

#define LED1_ON()   FL_GPIO_ResetOutputPin(LED1_GPIO, LED1_PIN)
#define LED1_OFF()  FL_GPIO_SetOutputPin(LED1_GPIO, LED1_PIN)
#define LED1_TOG()  FL_GPIO_ToggleOutputPin(LED1_GPIO, LED1_PIN)

void LED_Init(void);
void LED_Handler(void);
void LED0_Blink_Start(uint32_t ON_period, uint32_t OFF_period);
void LED0_Blink_Stop(void);
void LED1_Blink_Start(uint32_t ON_period, uint32_t OFF_period);
void LED1_Blink_Stop(void);


