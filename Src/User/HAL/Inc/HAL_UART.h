/*
 * @Author: Kun
 * @Date: 2025-06-30 22:05:05
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-08-05 22:11:56
 * @FilePath: \MusicPlayerVer2.1\HAL\HAL_UART.h
 * @Description: 
 * 
 */
#include "fm33fk5xx_fl.h"

extern void UARTx_Init(UART_Type *UARTx,u32 Baudrate);
extern void UARTx_Test(UART_Type *UARTx);
extern void UARTx_Tx_Poll(UART_Type *UARTx);
extern void UARTx_Rx_Poll(UART_Type *UARTx);
extern void UARTx_Wkup_Test(UART_Type *UARTx);
extern void UARTx_RTS_CTS_GPIO_Init(UART_Type *UARTx);
extern void UARTx_RTS_CTS_Test(UART_Type *UARTx);

//my fuc
void Uart_SendString(UART_Type *UARTx, char *str);
void Serial_Printf(UART_Type *UARTx,char *format, ...);

