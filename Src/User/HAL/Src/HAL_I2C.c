#include "HAL_I2C.h"

#define I2C_TIMEOUT 0xFFFFU   // I2C超时时间
#define I2CSMB_TIMEOUT 0xFFFFU // I2C超时时间
#define I2CREAD 1            // I2C读操作
#define I2CWRITE 0           // I2C写操作

#define STARTBIT 0
#define RESTARTBIT 1
#define STOPBIT 2

// I2C0
// SCL PA10
// SDA PA11

// I2C1
// SCL PB15
// SDA PE8
void I2C0_Init(void)
{
    FL_I2C_DeInit(I2C0);
    FL_GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.pin = FL_GPIO_PIN_10 | FL_GPIO_PIN_11;    /*配置GPIO的引脚号*/
    GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;              /*配置GPIO的功能模式*/
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_OPENDRAIN;    /*配置GPIO的输出模式*/
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;             /*配置GPIO上拉下拉模式*/
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;     /*配置GPIO数字重定向功能*/
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3; /*配置GPIO驱动能力*/
    GPIO_InitStruct.analogSwitch = FL_DISABLE;                /*配置GPIO模拟开关功能*/
    (void)FL_GPIO_Init(GPIOA, &GPIO_InitStruct);              /*GPIO初始化*/

    FL_I2C_MasterMode_InitTypeDef defaultInitStruct;
    defaultInitStruct.baudRate = 400000U;                   /*I2C波特率设置*/
    (void)FL_I2C_MasterMode_Init(I2C0, &defaultInitStruct); /*I2C初始化*/
}
void I2C1_Init(void)
{

    // FL_I2C_DeInit(I2C1);

    FL_GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.pin = FL_GPIO_PIN_15;
    GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;              /*配置GPIO的功能模式*/
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_OPENDRAIN;    /*配置GPIO的输出模式*/
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;             /*配置GPIO上拉下拉模式*/
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;     /*配置GPIO数字重定向功能*/
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3; /*配置GPIO驱动能力*/
    GPIO_InitStruct.analogSwitch = FL_DISABLE;                /*配置GPIO模拟开关功能*/
    (void)FL_GPIO_Init(GPIOB, &GPIO_InitStruct);              /*GPIO初始化*/

    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
    GPIO_InitStruct.pin = FL_GPIO_PIN_8;
    (void)FL_GPIO_Init(GPIOE, &GPIO_InitStruct); /*GPIO初始化*/

    FL_I2C_MasterMode_InitTypeDef defaultInitStruct;
    defaultInitStruct.baudRate = 200000U;                   /*I2C波特率设置*/
    (void)FL_I2C_MasterMode_Init(I2C1, &defaultInitStruct); /*I2C初始化*/
}


uint8_t HAL_I2C_Transmit(I2C_Type *I2Cx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len)
{
    uint16_t timeout = 0;
    FL_I2C_Master_EnableI2CStart(I2Cx);
    while (!FL_I2C_Master_IsActiveFlag_Start(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_IsActiveFlag_Start(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 1;
    else
        timeout = 0; // start failed
    FL_I2C_Master_WriteTXBuff(I2Cx, Device);
    while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 2;
    else
        timeout = 0; // send device failed
    FL_I2C_Master_WriteTXBuff(I2Cx, Addr);
    while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 3;
    else
        timeout = 0; // send addr failed
    for (uint16_t i = 0; i < Len; i++)
    {
        FL_I2C_Master_WriteTXBuff(I2Cx, Buf[i]);
        while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
            ;
        FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
        if (timeout >= I2C_TIMEOUT)
            return 4;
        else
            timeout = 0; // send data failed
    }
    FL_I2C_Master_EnableI2CStop(I2Cx);
    while (!FL_I2C_Master_IsActiveFlag_Stop(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_IsActiveFlag_Stop(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 6;
    else
        timeout = 0; // stop failed
    return 0;
}

uint8_t HAL_I2C_Receive(I2C_Type *I2Cx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len)
{
    uint16_t timeout = 0;
    FL_I2C_Master_EnableI2CStart(I2Cx);
    while (!FL_I2C_Master_IsActiveFlag_Start(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    if (timeout >= I2C_TIMEOUT)
        return 1;
    else
        timeout = 0; // start failed
    FL_I2C_Master_WriteTXBuff(I2Cx, Device);
    while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 2;
    else
        timeout = 0; // send device failed
    FL_I2C_Master_WriteTXBuff(I2Cx, Addr);
    while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 3;
    else
        timeout = 0; // send addr failed
    FL_I2C_Master_EnableI2CRestart(I2Cx);
    while (!FL_I2C_Master_IsActiveFlag_Start(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    if (timeout >= I2C_TIMEOUT)
        return 4;
    else
        timeout = 0; // restart failed
    FL_I2C_Master_WriteTXBuff(I2Cx, Device | 0x01);
    while (!FL_I2C_Master_IsActiveFlag_TXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    FL_I2C_Master_ClearFlag_TXComplete(I2Cx);
    if (timeout >= I2C_TIMEOUT)
        return 5;
    else
        timeout = 0; // send device failed
    for (uint16_t i = 0; i < Len; i++)
    {
        FL_I2C_Master_EnableRX(I2Cx); // 配置接收使能
        if (i < (Len - 1))
        {
            FL_I2C_Master_SetRespond(I2Cx, FL_I2C_MASTER_RESPOND_ACK);
        }
        else
        {
            FL_I2C_Master_SetRespond(I2Cx, FL_I2C_MASTER_RESPOND_NACK);
        }
        while (!FL_I2C_Master_IsActiveFlag_RXComplete(I2Cx) && timeout++ < I2C_TIMEOUT)
            ;
        if (timeout >= I2C_TIMEOUT)
            return 6;
        else
            timeout = 0; // receive data failed
        Buf[i] = FL_I2C_Master_ReadRXBuff(I2Cx);
        FL_I2C_Master_ClearFlag_RXComplete(I2Cx);
    }
    FL_I2C_Master_EnableI2CStop(I2Cx);
    while (!FL_I2C_Master_IsActiveFlag_Stop(I2Cx) && timeout++ < I2C_TIMEOUT)
        ;
    if (timeout >= I2C_TIMEOUT)
        return 7;
    else
        timeout = 0; // stop failed
    return 0;
}

void I2CSMB1_Init(void)
{
    // FL_I2C_SMBUS_DeInit(I2CSMB1); //会导致i2c1失败？？？？
    // PB8 PB9
    FL_GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.pin = FL_GPIO_PIN_8 | FL_GPIO_PIN_9;
    GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_OPENDRAIN;
    GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
    GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
    GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
    GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
    GPIO_InitStruct.analogSwitch = FL_DISABLE;
    FL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    FL_I2C_SMBUS_MasterMode_InitTypeDef I2C_SMBUS_MasterMode_InitStruct = {0};
    I2C_SMBUS_MasterMode_InitStruct.clockSource = FL_CMU_I2CSMB1_CLK_SOURCE_APBCLK;
    I2C_SMBUS_MasterMode_InitStruct.baudRate = 400000U;
    FL_I2C_SMBUS_MasterMode_Init(I2CSMB1, &I2C_SMBUS_MasterMode_InitStruct);
}

uint8_t HAL_I2CSMB_Transmit(I2CSMB_Type *I2CSMBx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len)
{
    uint16_t timeout = 0;
    FL_I2CSMB_EnableStart(I2CSMBx);
    while (FL_I2CSMB_IsEnabledStart(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 1;
    else
        timeout = 0; // start failed
    FL_I2CSMB_WriteTXBuff(I2CSMBx, Device);
    while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 2;
    else
        timeout = 0; // send device failed
    FL_I2CSMB_WriteTXBuff(I2CSMBx, Addr);
    while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 3;
    else
        timeout = 0; // send addr failed
    for (uint16_t i = 0; i < Len; i++)
    {
        while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
            ;
        if (timeout >= I2CSMB_TIMEOUT)
            return 4;
        else
            timeout = 0; // send data failed
        FL_I2CSMB_WriteTXBuff(I2CSMBx, Buf[i]);
    }
    FL_I2CSMB_EnableStop(I2CSMBx);
    while (FL_I2CSMB_IsEnabledStop(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 5;
    else
        timeout = 0; // stop failed
    return 0;
}

uint8_t HAL_I2CSMB_Receive(I2CSMB_Type *I2CSMBx, uint8_t Device, uint8_t Addr, uint8_t *Buf, uint16_t Len)
{
    uint16_t timeout = 0;
    FL_I2CSMB_EnableStart(I2CSMBx);
    while (FL_I2CSMB_IsEnabledStart(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 1;
    else
        timeout = 0; // start failed
    FL_I2CSMB_WriteTXBuff(I2CSMBx, Device);
    while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 2;
    else
        timeout = 0; // send device failed
    FL_I2CSMB_WriteTXBuff(I2CSMBx, Addr);
    while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 3;
    else
        timeout = 0; // send Addr failed
    FL_I2CSMB_EnableRestart(I2CSMBx);
    while (FL_I2CSMB_IsEnabledRestart(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 4;
    else
        timeout = 0; // repeat start failed
    FL_I2CSMB_WriteTXBuff(I2CSMBx, Device | 0x01);
    while (FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 5;
    else
        timeout = 0; // send device failed
    for (uint16_t i = 0; i < Len; i++)
    {
        Buf[i] = FL_I2CSMB_ReadRXBuff(I2CSMBx);
        while (!FL_I2CSMB_IsActiveFlag_BusBusy(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
            ;
        if (timeout >= I2CSMB_TIMEOUT)
            return 6;
        else
            timeout = 0; // receive data failed
    }
    FL_I2CSMB_EnableStop(I2CSMBx);
    while (FL_I2CSMB_IsEnabledStop(I2CSMBx) && timeout++ < I2CSMB_TIMEOUT)
        ;
    if (timeout >= I2CSMB_TIMEOUT)
        return 7;
    else
        timeout = 0; // stop failed
    return 0;
}