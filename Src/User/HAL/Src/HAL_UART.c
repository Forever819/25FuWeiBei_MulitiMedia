#include "HAL_UART.h"
#include <stdarg.h>


struct UARTOpStruct
{
    uint8_t *TxBuf; // 发送数据指针
    uint8_t TxLen;  // 待发送数据长度
    uint8_t TxOpc;  // 已发送数据长度
    uint8_t *RxBuf; // 接收数据指针
    uint8_t RxLen;  // 待接收数据长度
    uint8_t RxOpc;  // 已接收数据长度
};
struct UARTOpStruct UARTxOp;

void UART0_IRQHandler(void)
{
    uint8_t tmp08;


    // 唤醒中断处理
    if ((FL_ENABLE == FL_UART_IsEnabledIT_FallingEdgeWakeup(UART0)) && (FL_SET == FL_UART_IsActiveFlag_FallingEdgeWakeup(UART0)))
    {
        FL_UART_ClearFlag_FallingEdgeWakeup(UART0); // 唤醒中断标志清除
    }

    // 接收超时中断处理
    if ((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART0)) && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART0)))
    {
        FL_UART_ClearFlag_RXBuffTimeout(UART0); // 接收超时中断标志清除
    }

    // 接收中断处理
    if ((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART0)) && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART0)))
    {
        // 中断转发接收到的数据
        tmp08 = FL_UART_ReadRXBuff(UART0); // 接收中断标志可通过读取rxreg寄存器清除
        FL_UART_WriteTXBuff(UART0, tmp08); // 发送
    }

    // 发送中断处理
    if ((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART0)) && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART0)))
    {
        // 发送中断标志可通过写txreg寄存器清除或txif写1清除
        // 发送指定长度的数据
        if (UARTxOp.TxOpc < UARTxOp.TxLen)
        {
            FL_UART_WriteTXBuff(UART0, UARTxOp.TxBuf[UARTxOp.TxOpc]); // 发送一个数据
            UARTxOp.TxOpc++;
        }

        FL_UART_ClearFlag_TXShiftBuffEmpty(UART0); // 清除发送中断标志

        if (UARTxOp.TxOpc == UARTxOp.TxLen)
        {
            FL_UART_DisableIT_TXShiftBuffEmpty(UART0);
        }
    }
}

// void UART1_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //唤醒中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_FallingEdgeWakeup(UART1))
//             && (FL_SET == FL_UART_IsActiveFlag_FallingEdgeWakeup(UART1)))
//     {
//         FL_UART_ClearFlag_FallingEdgeWakeup(UART1);//唤醒中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART1))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART1)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART1);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }

//    //接收中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART1))
//            && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART1)))
//    {
//        //中断转发接收到的数据
//        tmp08 = FL_UART_ReadRXBuff(UART1);//接收中断标志可通过读取rxreg寄存器清除
//        FL_UART_WriteTXBuff(UART1, tmp08);//发送
//    }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART1))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART1)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART1, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART1);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART1);
//        }
//    }
//}

// void UART2_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //唤醒中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_FallingEdgeWakeup(UART2))
//             && (FL_SET == FL_UART_IsActiveFlag_FallingEdgeWakeup(UART2)))
//     {
//         FL_UART_ClearFlag_FallingEdgeWakeup(UART2);//唤醒中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART2))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART2)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART2);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART2))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART2)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART2);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART2, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART2))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART2)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART2, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART2);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART2);
//        }
//    }
//}

// void UART3_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //唤醒中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_FallingEdgeWakeup(UART3))
//             && (FL_SET == FL_UART_IsActiveFlag_FallingEdgeWakeup(UART3)))
//     {
//         FL_UART_ClearFlag_FallingEdgeWakeup(UART3);//唤醒中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART3))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART3)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART3);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART3))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART3)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART3);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART3, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART3))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART3)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART3, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART3);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART3);
//        }
//    }
//}

// void UART4_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART4))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART4)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART4);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART4))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART4)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART4);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART4, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART4))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART4)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART4, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART4);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART4);
//        }
//    }
//}

// void UART5_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART5))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART5)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART5);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART5))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART5)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART5);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART5, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART5))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART5)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART5, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART5);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART5);
//        }
//    }
//}

// void UART6_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART6))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART6)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART6);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART6))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART6)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART6);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART6, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART6))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART6)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART6, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART6);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART6);
//        }
//    }
//}

// void UART7_IRQHandler(void)
//{
//     uint8_t tmp08;
//     //接收超时中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXTimeout(UART7))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffTimeout(UART7)))
//     {
//         FL_UART_ClearFlag_RXBuffTimeout(UART7);//接收超时中断标志清除
//         //        LED0_TOG();               //LED0 翻转
//     }
//     //接收中断处理
//     if((FL_ENABLE == FL_UART_IsEnabledIT_RXBuffFull(UART7))
//             && (FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART7)))
//     {
//         //中断转发接收到的数据
//         tmp08 = FL_UART_ReadRXBuff(UART7);//接收中断标志可通过读取rxreg寄存器清除
//         FL_UART_WriteTXBuff(UART7, tmp08);//发送
//     }

//    //发送中断处理
//    if((FL_ENABLE == FL_UART_IsEnabledIT_TXShiftBuffEmpty(UART7))
//            && (FL_SET == FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART7)))
//    {
//        //发送中断标志可通过写txreg寄存器清除或txif写1清除
//        //发送指定长度的数据
//        if(UARTxOp.TxOpc < UARTxOp.TxLen)
//        {
//            FL_UART_WriteTXBuff(UART7, UARTxOp.TxBuf[UARTxOp.TxOpc]); //发送一个数据
//            UARTxOp.TxOpc++;
//        }

//        FL_UART_ClearFlag_TXShiftBuffEmpty(UART7);  //清除发送中断标志

//        if(UARTxOp.TxOpc == UARTxOp.TxLen)
//        {
//            FL_UART_DisableIT_TXShiftBuffEmpty(UART7);
//        }
//    }
//}

// void UARTx_InfraredModulate_Init(UART_Type *UARTx)
//{
//     /*IO CONFIG*/
//     FL_UART_InfraRed_InitTypeDef    InfraredModulateInitStruct;

//    InfraredModulateInitStruct.polarity = FL_UART_INFRARED_POLARITY_NORMAL;
//    InfraredModulateInitStruct.modulationDuty = 50;
//    InfraredModulateInitStruct.modulationFrequency = 38000;

//    FL_UART_InfraRed_Init(UARTx, &InfraredModulateInitStruct);
//}

void UARTx_Init(UART_Type *UARTx, u32 Baudrate)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct;
    FL_NVIC_ConfigTypeDef InterruptConfigStruct;
    FL_UART_InitTypeDef defaultInitStruct;

    switch ((uint32_t)UARTx)
    {
    case UART0_BASE:
        GPIO_InitStruct.pin = FL_GPIO_PIN_0 | FL_GPIO_PIN_1;
        GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
        GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
        GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        GPIO_InitStruct.analogSwitch = FL_DISABLE;
        FL_GPIO_Init(GPIOF, &GPIO_InitStruct);

        //          GPIO_InitStruct.pin = FL_GPIO_PIN_4|FL_GPIO_PIN_5;
        //          GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        //          GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        //          GPIO_InitStruct.pull = FL_GPIO_PULLUP_ENABLE;
        //          GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON1;
        //          GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        //          GPIO_InitStruct.analogSwitch = FL_DISABLE;
        //          FL_GPIO_Init( GPIOA, &GPIO_InitStruct );

        defaultInitStruct.clockSrc = FL_CMU_UART0_CLK_SOURCE_APBCLK;
        /*NVIC中断配置*/
        InterruptConfigStruct.preemptPriority = 2;
        FL_NVIC_Init(&InterruptConfigStruct, UART0_IRQn);
        break;
//     
    default:
        break;
    }

    defaultInitStruct.baudRate = Baudrate;
    defaultInitStruct.dataWidth = FL_UART_DATA_WIDTH_8B;
    defaultInitStruct.stopBits = FL_UART_STOP_BIT_WIDTH_1B;
    defaultInitStruct.parity = FL_UART_PARITY_NONE;
    defaultInitStruct.transferDirection = FL_UART_DIRECTION_TX_RX;
    FL_UART_Init(UARTx, &defaultInitStruct);
}

void UARTx_Wkup_Test(UART_Type *UARTx)
{
    // 打开休眠唤醒（下降沿唤醒）
    FL_UART_ClearFlag_FallingEdgeWakeup(UARTx);
    FL_UART_EnableIT_FallingEdgeWakeup(UARTx);
    FL_UART_EnableFallingEdgeWakeup(UARTx);
}

// CTS RTS 引脚初始化

void UARTx_RTS_CTS_GPIO_Init(UART_Type *UARTx)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct;

    switch ((uint32_t)UARTx)
    {
    case UART0_BASE:
        GPIO_InitStruct.pin = FL_GPIO_PIN_2 | FL_GPIO_PIN_3; // RTS /CTS
        GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        GPIO_InitStruct.pull = FL_ENABLE;
        GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
        GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        GPIO_InitStruct.analogSwitch = FL_DISABLE;
        FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        break;
    case UART1_BASE:
        GPIO_InitStruct.pin = FL_GPIO_PIN_10 | FL_GPIO_PIN_11; // RTS /CTS
        GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        GPIO_InitStruct.pull = FL_ENABLE;
        GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
        GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        GPIO_InitStruct.analogSwitch = FL_DISABLE;
        FL_GPIO_Init(GPIOB, &GPIO_InitStruct);
        break;
    case UART2_BASE:
        GPIO_InitStruct.pin = FL_GPIO_PIN_3 | FL_GPIO_PIN_4; // RTS /CTS
        GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        GPIO_InitStruct.pull = FL_ENABLE;
        GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
        GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        GPIO_InitStruct.analogSwitch = FL_DISABLE;
        FL_GPIO_Init(GPIOE, &GPIO_InitStruct);
        break;
    case UART3_BASE:
        GPIO_InitStruct.pin = FL_GPIO_PIN_5 | FL_GPIO_PIN_6; // RTS /CTS
        GPIO_InitStruct.mode = FL_GPIO_MODE_DIGITAL;
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_PUSHPULL;
        GPIO_InitStruct.pull = FL_ENABLE;
        GPIO_InitStruct.remapPin = FL_GPIO_PINREMAP_FUNCTON3;
        GPIO_InitStruct.driveStrength = FL_GPIO_DRIVESTRENGTH_X3;
        GPIO_InitStruct.analogSwitch = FL_DISABLE;
        FL_GPIO_Init(GPIOE, &GPIO_InitStruct);
        break;
    default:
        break;
    }
}

// my fuc
int fputc(int ch, FILE *f)
{
    // 通过UART发送一个字节
    FL_UART_WriteTXBuff(UART0, ch); // 将发送数据写入发送寄存器
    while (FL_SET != FL_UART_IsActiveFlag_TXShiftBuffEmpty(UART0))
        ; // 等待发送完成
    FL_UART_ClearFlag_TXShiftBuffEmpty(UART0);
    return ch;
}

void Uart_SendString(UART_Type *UARTx, char *str)
{
    while (*str != '\0')
    {
        FL_UART_WriteTXBuff(UARTx, *str++);
        while (FL_SET != FL_UART_IsActiveFlag_TXShiftBuffEmpty(UARTx))
            ; // 等待发送完成
        FL_UART_ClearFlag_TXShiftBuffEmpty(UARTx);
    }
}
