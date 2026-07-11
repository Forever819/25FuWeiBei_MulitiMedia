// Encoding: UTF-8
#include "debug.h"
#include "main.h"
#include "fm33fk5xx_fl.h"

extern void FL_DelayMs(uint32_t count);

void DebugInit(void)
{
    uint32_t count;
    
    FL_GPIO_InitTypeDef gpioInitStruct = {0};
    FL_UART_InitTypeDef uartInitStruct = {0};   

    gpioInitStruct.pin        = UART_PIN;
    gpioInitStruct.mode       = FL_GPIO_MODE_DIGITAL;
    gpioInitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;   
    gpioInitStruct.pull       = FL_ENABLE;
    gpioInitStruct.remapPin   = FL_DISABLE;
    FL_GPIO_Init(UART_GPIO, &gpioInitStruct);

    uartInitStruct.clockSrc = FL_CMU_UART0_CLK_SOURCE_APBCLK;
	
	uartInitStruct.baudRate            = 115200;							        //������
	uartInitStruct.dataWidth           = FL_UART_DATA_WIDTH_8B;			      	//����λ��
	uartInitStruct.stopBits            = FL_UART_STOP_BIT_WIDTH_1B;				//ֹͣλ
	uartInitStruct.parity              = FL_UART_PARITY_EVEN;				        //��żУ��
	uartInitStruct.transferDirection   = FL_UART_DIRECTION_TX_RX;	                //����-����ʹ��
	FL_UART_Init(UART0, &uartInitStruct);	
    
    FL_GPIO_ResetOutputPin(LED0_GPIO, LED0_PIN);
    
    gpioInitStruct.pin = LED0_PIN;
    gpioInitStruct.mode = FL_GPIO_MODE_OUTPUT;
    gpioInitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
    gpioInitStruct.pull = FL_DISABLE;
    FL_GPIO_Init(LED0_GPIO, &gpioInitStruct);
    
    count = 5;
    while (count--)
    {
        LED0_ON(); 
        FL_DelayMs(100); 
        LED0_OFF(); 
        FL_DelayMs(100);
    }
}

void DebugDeInit(void)
{
    
}

__WEAK int32_t DebugPutchar(int32_t ch)
{
    FL_UART_WriteTXBuff(UART0, ch);
    while(FL_UART_IsActiveFlag_TXBuffEmpty(UART0) != FL_SET);
    
    return ch;
}

__WEAK int32_t DebugPrintf(char *format, ...)
{
    int32_t length, i;
    char buffer[64];
    va_list args;
    
    va_start(args, format);
    length = vsprintf(buffer, format, args);
    for (i = 0; i < length; i++)
    {
        DebugPutchar(buffer[i]);
    }
    va_end(args);
    
    return length;
}
