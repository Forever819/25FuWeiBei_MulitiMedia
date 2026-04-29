#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "fm33fk5xx_fl.h"

int32_t UartInit(UART_Type *UARTx);
int32_t UartDeInit(UART_Type *UARTx);

int32_t UartSetConfig(UART_Type *UARTx, uint8_t *config);
int32_t UartGetConfig(UART_Type *UARTx, uint8_t *config);

int32_t UartTransmit(UART_Type *UARTx, uint8_t *data, uint16_t length);
int32_t UartReceive(UART_Type *UARTx, uint8_t *data, uint16_t length);

uint16_t UartTransmitDataSize(UART_Type *UARTx);
uint16_t UartReceiveDataSize(UART_Type *UARTx);

#endif
