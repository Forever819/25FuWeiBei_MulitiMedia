#include "fm33fk5xx_fl.h"

void I2C0_Init(void);
void I2C1_Init(void);
uint8_t I2C_Write_Bottom(I2C_Type *I2Cx, uint8_t Device, uint16_t Addr, uint8_t AddrLen, uint8_t *Buf, uint16_t Len);
uint8_t I2C_Read_Bottom(I2C_Type *I2Cx, uint8_t Device, uint16_t Addr, uint8_t AddrLen, uint8_t *Buf, uint16_t Len);
uint8_t HAL_I2C_Transmit(I2C_Type *I2Cx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len);
uint8_t HAL_I2C_Receive(I2C_Type *I2Cx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len);

void I2CSMB1_Init(void);
uint8_t HAL_I2CSMB_Transmit(I2CSMB_Type *I2CSMBx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len);
uint8_t HAL_I2CSMB_Receive(I2CSMB_Type *I2CSMBx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len);
