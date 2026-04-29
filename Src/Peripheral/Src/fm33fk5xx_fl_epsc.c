/**
  ****************************************************************************************************
  * @file    fm33fk5xx_fl_adc.c
  * @author  FMSH Application Team
  * @brief   Src file of EPSC FL Module
  ****************************************************************************************************
  * @attention
  *
  * Copyright (c) [2021] [Fudan Microelectronics]
  * THIS SOFTWARE is licensed under Mulan PSL v2.
  * You can use this software according to the terms and conditions of the Mulan PSL v2.
  * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
  * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
  * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
  * See the Mulan PSL v2 for more details.
  *
  ****************************************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "fm33fk5xx_fl.h"

/** @addtogroup fm33fk5xx_FL_Driver
  * @{
  */

/** @addtogroup EPSC
  * @{
  */

#ifdef FL_EPSC_DRIVER_ENABLED

/* Private macros ------------------------------------------------------------*/
/** @addtogroup EPSC_FL_Private_Macros
  * @{
  */

#define         IS_FL_EPSC_INSTANCE(INSTANCE)                   ((INSTANCE) == EPSC)

#define         IS_FL_EPSC_NORSRAM_BANK(__VALUE__)              (((__VALUE__) == FL_EPSC_BANK1_NORSRAM1)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_BANK1_NORSRAM2)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_BANK1_NORSRAM3)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_BANK1_NORSRAM4))

#define         IS_FL_EPSC_MUX(__VALUE__)                       (((__VALUE__) == FL_DISABLE)||\
                                                                                                                                    ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_MEMORY(__VALUE__)                    (((__VALUE__) == FL_EPSC_NCR_MEMORY_TYPE_SRAM)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NCR_MEMORY_TYPE_PSRAM)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NCR_MEMORY_TYPE_NOR_FLASH))

#define         IS_FL_EPSC_MEMORY_WIDTH(__VALUE__)              (((__VALUE__) == FL_EPSC_NCR_MEMORY_WIDTH_8B)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NCR_MEMORY_WIDTH_16B))

#define         IS_FL_EPSC_BURSTMODE(__VALUE__)                 (((__VALUE__) == FL_DISABLE)||\
                                                                  ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_WRITE_BURST(__VALUE__)               (((__VALUE__) == FL_EPSC_NCR_SYNC_MODE_ASYNC)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NCR_SYNC_MODE_SYNC))

#define         IS_FL_EPSC_WAITE_SIGNAL(__VALUE__)              (((__VALUE__) == FL_DISABLE)||\
                                                                                                                                    ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_ASYNWAIT(__VALUE__)                  (((__VALUE__) == FL_DISABLE)||\
                                                                  ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_WAIT_POLARITY(__VALUE__)             (((__VALUE__) == FL_EPSC_NCR_POLARITY_LOW)||\
                                                                  ((__VALUE__) == FL_EPSC_NCR_POLARITY_HIGH))

#define         IS_FL_EPSC_WAIT_SIGNAL_ACTIVE(__VALUE__)        (((__VALUE__) == FL_EPSC_NCR_ACTIVE_STATE_BEFORE)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NCR_ACTIVE_STATE_DURING))

#define         IS_FL_EPSC_WRITE_OPERATION(__VALUE__)           (((__VALUE__) == FL_DISABLE)||\
                                                                  ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_EXTENDED_MODE(__VALUE__)             (((__VALUE__) == FL_DISABLE)||\
                                                                  ((__VALUE__) == FL_ENABLE))

#define         IS_FL_EPSC_ADDRESS_SETUP_TIME(__VALUE__)        ((__VALUE__) <= 0xF)

#define         IS_FL_EPSC_ADDRESS_HOLD_TIME(__VALUE__)         (((__VALUE__) > 0) && ((__VALUE__) <= 0xF))

#define         IS_FL_EPSC_DATASETUP_TIME(__VALUE__)            (((__VALUE__) > 0) && ((__VALUE__) <= 0xFF))

#define         IS_FL_EPSC_NTR_TURNAROUND_TIME(__VALUE__)       (((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_0CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_1CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_2CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_3CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_4CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_5CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_6CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_7CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_8CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_9CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_10CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_11CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_12CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_13CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_14CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_BUS_TRUNAROUND_15CLK))

#define         IS_FL_EPSC_NTR_CLK_DIV(__VALUE__)                   (((__VALUE__) == FL_EPSC_NTR_CLK_DIV2)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV3)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV4)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV5)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV6)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV7)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV8)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV9)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV10)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV11)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV12)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV13)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV14)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV15)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_CLK_DIV16))

#define         IS_FL_EPSC_NTR_DATA_LATENCY(__VALUE__)          (((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_2CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_3CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_4CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_5CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_6CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_7CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_8CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_9CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_10CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_11CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_12CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_13CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_14CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_15CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_16CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_DATA_LATENCY_17CLK))

#define         IS_FL_EPSC_NTR_ACCESS_MODE(__VALUE__)           (((__VALUE__) == FL_EPSC_NTR_EXTMOD_MODE_A)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_EXTMOD_MODE_B)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_EXTMOD_MODE_C||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NTR_EXTMOD_MODE_D)))

#define         IS_FL_EPSC_NWTR_TURNAROUND_TIME(__VALUE__)      (((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_0CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_1CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_2CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_3CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_4CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_5CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_6CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_7CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_8CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_9CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_10CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_11CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_12CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_13CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_14CLK)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_BUS_TRUNAROUND_15CLK))

#define         IS_FL_EPSC_NWTR_ACCESS_MODE(__VALUE__)          (((__VALUE__) == FL_EPSC_NWTR_EXTMOD_MODE_A)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_EXTMOD_MODE_B)||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_EXTMOD_MODE_C||\
                                                                                                                                    ((__VALUE__) == FL_EPSC_NWTR_EXTMOD_MODE_D)))
/**
  * @brief  EPSC
  *
  * @param  EPSCx  
  *
  * @retval ErrorStatus
  *         -FL_FAIL 
  *         -FL_PASS EPSC
  */
FL_ErrorStatus  FL_EPSC_NORSRAM_DeInit(EPSC_Type *EPSCx)
{
    FL_ErrorStatus status = FL_PASS;
    /*  */
    assert_param(IS_FL_EPSC_INSTANCE(EPSCx));
    /*  */
    FL_RMU_EnablePeripheralReset(RMU);
    FL_RMU_EnableResetAPBPeripheral(RMU, FL_RMU_RSTAPB_EPSC);
    FL_RMU_DisableResetAPBPeripheral(RMU, FL_RMU_RSTAPB_EPSC);
    FL_RMU_EnableResetAPBPeripheral(RMU, FL_RMU_RSTAPB_EPSC);
    FL_RMU_DisableResetAPBPeripheral(RMU, FL_RMU_RSTAPB_EPSC);
    FL_RMU_DisablePeripheralReset(RMU);
    return status;
}
/**
  * @brief  EPSCx
  *
  * @param  EPSCx  
  * @param  EPSC_InitStruct  @ref EPSC_NORSRAM_InitTypeDef EPSC
  *
  * @retval ErrorStatus
  *         -FL_FAIL 
  *         -FL_PASS EPSC
  */
FL_ErrorStatus FL_EPSC_NORSRAM_Init(EPSC_Type *EPSCx, EPSC_NORSRAM_InitTypeDef  *EPSC_InitStruct)
{
    FL_ErrorStatus status = FL_FAIL;

    if(EPSC_InitStruct != NULL)
    {
        assert_param(IS_FL_EPSC_NORSRAM_BANK(EPSC_InitStruct->NSBank));
        assert_param(IS_FL_EPSC_MUX(EPSC_InitStruct->DataAddressMux));
        assert_param(IS_FL_EPSC_MEMORY(EPSC_InitStruct->MemoryType));
        assert_param(IS_FL_EPSC_MEMORY_WIDTH(EPSC_InitStruct->MemoryDataWidth));
        assert_param(IS_FL_EPSC_BURSTMODE(EPSC_InitStruct->BurstAccessMode));
        assert_param(IS_FL_EPSC_WRITE_BURST(EPSC_InitStruct->WriteBurst));
        assert_param(IS_FL_EPSC_WAITE_SIGNAL(EPSC_InitStruct->WaitSignal));
        assert_param(IS_FL_EPSC_ASYNWAIT(EPSC_InitStruct->AsynchronousWait));
        assert_param(IS_FL_EPSC_WAIT_POLARITY(EPSC_InitStruct->WaitSignalPolarity));
        assert_param(IS_FL_EPSC_WAIT_SIGNAL_ACTIVE(EPSC_InitStruct->WaitSignalActive));
        assert_param(IS_FL_EPSC_WRITE_OPERATION(EPSC_InitStruct->WriteOperation));
        assert_param(IS_FL_EPSC_EXTENDED_MODE(EPSC_InitStruct->ExtendedMode));
        assert_param(IS_FL_EPSC_ADDRESS_SETUP_TIME(EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime));
        assert_param(IS_FL_EPSC_ADDRESS_HOLD_TIME(EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime));
        assert_param(IS_FL_EPSC_DATASETUP_TIME(EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime));
        assert_param(IS_FL_EPSC_NTR_TURNAROUND_TIME(EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration));
        assert_param(IS_FL_EPSC_NTR_CLK_DIV(EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision));
        assert_param(IS_FL_EPSC_NTR_DATA_LATENCY(EPSC_InitStruct->ReadWriteTimingStruct->DataLatency));
        assert_param(IS_FL_EPSC_NTR_ACCESS_MODE(EPSC_InitStruct->ReadWriteTimingStruct->AccessMode));

        FL_CMU_EnableGroup3BusClock(FL_CMU_GROUP3_BUSCLK_EPSC);
        switch(EPSC_InitStruct->NSBank)
        {
            case FL_EPSC_BANK1_NORSRAM1:
            {
                /**/
                if(EPSC_InitStruct->DataAddressMux)
                {
                    FL_EPSC_EnableNCR1_DataAddressMux(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_DataAddressMux(EPSC);
                }
                /**/
                FL_EPSC_SetNCR1_MemoryType(EPSC, EPSC_InitStruct->MemoryType);
                /**/
                FL_EPSC_SetNCR1_MemoryBusWidth(EPSC, EPSC_InitStruct->MemoryDataWidth);
                /**/
                if(EPSC_InitStruct->BurstAccessMode)
                {
                    FL_EPSC_EnableNCR1_BurstMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_BurstMode(EPSC);
                }
                /*burst*/
                FL_EPSC_SetNCR1_writeBurstMode(EPSC, EPSC_InitStruct->WriteBurst);
                /*wait*/
                if(EPSC_InitStruct->WaitSignal)
                {
                    FL_EPSC_EnableNCR1_WaitMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_WaitMode(EPSC);
                }
                /*wait*/
                if(EPSC_InitStruct->AsynchronousWait)
                {
                    FL_EPSC_EnableNCR1_AsynchronousWait(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_AsynchronousWait(EPSC);
                }
                /*wait*/
                FL_EPSC_SetNCR1_WaitPolarity(EPSC, EPSC_InitStruct->WaitSignalPolarity);
                /*wait*/
                FL_EPSC_SetNCR1_WaitTimingMode(EPSC, EPSC_InitStruct->WaitSignalActive);
                /**/
                if(EPSC_InitStruct->WriteOperation)
                {
                    FL_EPSC_EnableNCR1_WriteMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_WriteMode(EPSC);
                }
                /**/
                if(EPSC_InitStruct->ExtendedMode)
                {
                    FL_EPSC_EnableNCR1_ExtendedMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR1_ExtendedMode(EPSC);
                }
                /**/
                FL_EPSC_WriteNTR1_AddressSetState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime);
                /**/
                FL_EPSC_WriteNTR1_AddressHoldState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime);
                /**/
                FL_EPSC_WriteNTR1_DataState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime);
                /**/
                FL_EPSC_SetNTR1_BusTurnaroundCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration);
                /*EPSC_CLK*/
                FL_EPSC_SetNTR1_ClkPerscale(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision);
                /**/
                FL_EPSC_SetNTR1_DataLatencyCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataLatency);
                /**/
                FL_EPSC_SetNTR1_ExtendedMode(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AccessMode);
                if(EPSC_InitStruct->ExtendedMode == FL_ENABLE)
                {
                    assert_param(IS_FL_EPSC_ADDRESS_SETUP_TIME(EPSC_InitStruct->WriteTimingStruct->AddressSetupTime));
                    assert_param(IS_FL_EPSC_ADDRESS_HOLD_TIME(EPSC_InitStruct->WriteTimingStruct->AddressHoldTime));
                    assert_param(IS_FL_EPSC_DATASETUP_TIME(EPSC_InitStruct->WriteTimingStruct->DataSetupTime));
                    assert_param(IS_FL_EPSC_NWTR_TURNAROUND_TIME(EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration));
                    assert_param(IS_FL_EPSC_NWTR_ACCESS_MODE(EPSC_InitStruct->WriteTimingStruct->AccessMode));
                    /**/
                    FL_EPSC_WriteNWTR1_AddressSetState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressSetupTime);
                    /**/
                    FL_EPSC_WriteNWTR1_AddressHoldState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressHoldTime);
                    /**/
                    FL_EPSC_WriteNWTR1_DataState(EPSC, EPSC_InitStruct->WriteTimingStruct->DataSetupTime);
                    /**/
                    FL_EPSC_SetNWTR1_BusTurnaroundCycle(EPSC, EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration);
                    /**/
                    FL_EPSC_SetNWTR1_ExtendedMode(EPSC, EPSC_InitStruct->WriteTimingStruct->AccessMode);
                }
                FL_EPSC_EnableNCR1_MemoryBank(EPSC);
                status = FL_PASS;
                break;
            }
            case FL_EPSC_BANK1_NORSRAM2:
            {
                /**/
                if(EPSC_InitStruct->DataAddressMux)
                {
                    FL_EPSC_EnableNCR2_DataAddressMux(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_DataAddressMux(EPSC);
                }
                /**/
                FL_EPSC_SetNCR2_MemoryType(EPSC, EPSC_InitStruct->MemoryType);
                /**/
                FL_EPSC_SetNCR2_MemoryBusWidth(EPSC, EPSC_InitStruct->MemoryDataWidth);
                /**/
                if(EPSC_InitStruct->BurstAccessMode)
                {
                    FL_EPSC_EnableNCR2_BurstMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_BurstMode(EPSC);
                }
                /*burst*/
                FL_EPSC_SetNCR2_writeBurstMode(EPSC, EPSC_InitStruct->WriteBurst);
                /*wait*/
                if(EPSC_InitStruct->WaitSignal)
                {
                    FL_EPSC_EnableNCR2_WaitMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_WaitMode(EPSC);
                }
                /*wait*/
                if(EPSC_InitStruct->AsynchronousWait)
                {
                    FL_EPSC_EnableNCR2_AsynchronousWait(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_AsynchronousWait(EPSC);
                }
                /*wait*/
                FL_EPSC_SetNCR2_WaitPolarity(EPSC, EPSC_InitStruct->WaitSignalPolarity);
                /*wait*/
                FL_EPSC_SetNCR2_WaitTimingMode(EPSC, EPSC_InitStruct->WaitSignalActive);
                /**/
                if(EPSC_InitStruct->WriteOperation)
                {
                    FL_EPSC_EnableNCR2_WriteMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_WriteMode(EPSC);
                }
                /**/
                if(EPSC_InitStruct->ExtendedMode)
                {
                    FL_EPSC_EnableNCR2_ExtendedMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR2_ExtendedMode(EPSC);
                }
                /**/
                FL_EPSC_WriteNTR2_AddressSetState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime);
                /**/
                FL_EPSC_WriteNTR2_AddressHoldState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime);
                /**/
                FL_EPSC_WriteNTR2_DataState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime);
                /**/
                FL_EPSC_SetNTR2_BusTurnaroundCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration);
                /*EPSC_CLK*/
                FL_EPSC_SetNTR2_ClkPerscale(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision);
                /**/
                FL_EPSC_SetNTR2_DataLatencyCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataLatency);
                /**/
                FL_EPSC_SetNTR2_ExtendedMode(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AccessMode);
                if(EPSC_InitStruct->ExtendedMode == FL_ENABLE)
                {
                    assert_param(IS_FL_EPSC_ADDRESS_SETUP_TIME(EPSC_InitStruct->WriteTimingStruct->AddressSetupTime));
                    assert_param(IS_FL_EPSC_ADDRESS_HOLD_TIME(EPSC_InitStruct->WriteTimingStruct->AddressHoldTime));
                    assert_param(IS_FL_EPSC_DATASETUP_TIME(EPSC_InitStruct->WriteTimingStruct->DataSetupTime));
                    assert_param(IS_FL_EPSC_NWTR_TURNAROUND_TIME(EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration));
                    assert_param(IS_FL_EPSC_NWTR_ACCESS_MODE(EPSC_InitStruct->WriteTimingStruct->AccessMode));
                    /**/
                    FL_EPSC_WriteNWTR2_AddressSetState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressSetupTime);
                    /**/
                    FL_EPSC_WriteNWTR2_AddressHoldState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressHoldTime);
                    /**/
                    FL_EPSC_WriteNWTR2_DataState(EPSC, EPSC_InitStruct->WriteTimingStruct->DataSetupTime);
                    /**/
                    FL_EPSC_SetNWTR2_BusTurnaroundCycle(EPSC, EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration);
                    /**/
                    FL_EPSC_SetNWTR2_ExtendedMode(EPSC, EPSC_InitStruct->WriteTimingStruct->AccessMode);
                }
                FL_EPSC_EnableNCR2_MemoryBank(EPSC);
                status = FL_PASS;
                break;
            }
            case FL_EPSC_BANK1_NORSRAM3:
            {
                /**/
                if(EPSC_InitStruct->DataAddressMux)
                {
                    FL_EPSC_EnableNCR3_DataAddressMux(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_DataAddressMux(EPSC);
                }
                /**/
                FL_EPSC_SetNCR3_MemoryType(EPSC, EPSC_InitStruct->MemoryType);
                /**/
                FL_EPSC_SetNCR3_MemoryBusWidth(EPSC, EPSC_InitStruct->MemoryDataWidth);
                /**/
                if(EPSC_InitStruct->BurstAccessMode)
                {
                    FL_EPSC_EnableNCR3_BurstMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_BurstMode(EPSC);
                }
                /*burst*/
                FL_EPSC_SetNCR3_writeBurstMode(EPSC, EPSC_InitStruct->WriteBurst);
                /*wait*/
                if(EPSC_InitStruct->WaitSignal)
                {
                    FL_EPSC_EnableNCR3_WaitMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_WaitMode(EPSC);
                }
                /*wait*/
                if(EPSC_InitStruct->AsynchronousWait)
                {
                    FL_EPSC_EnableNCR3_AsynchronousWait(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_AsynchronousWait(EPSC);
                }
                /*wait*/
                FL_EPSC_SetNCR3_WaitPolarity(EPSC, EPSC_InitStruct->WaitSignalPolarity);
                /*wait*/
                FL_EPSC_SetNCR3_WaitTimingMode(EPSC, EPSC_InitStruct->WaitSignalActive);
                /**/
                if(EPSC_InitStruct->WriteOperation)
                {
                    FL_EPSC_EnableNCR3_WriteMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_WriteMode(EPSC);
                }
                /**/
                if(EPSC_InitStruct->ExtendedMode)
                {
                    FL_EPSC_EnableNCR3_ExtendedMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR3_ExtendedMode(EPSC);
                }
                /**/
                FL_EPSC_WriteNTR3_AddressSetState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime);
                /**/
                FL_EPSC_WriteNTR3_AddressHoldState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime);
                /**/
                FL_EPSC_WriteNTR3_DataState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime);
                /**/
                FL_EPSC_SetNTR3_BusTurnaroundCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration);
                /*EPSC_CLK*/
                FL_EPSC_SetNTR3_ClkPerscale(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision);
                /**/
                FL_EPSC_SetNTR3_DataLatencyCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataLatency);
                /**/
                FL_EPSC_SetNTR3_ExtendedMode(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AccessMode);
                if(EPSC_InitStruct->ExtendedMode == FL_ENABLE)
                {
                    assert_param(IS_FL_EPSC_ADDRESS_SETUP_TIME(EPSC_InitStruct->WriteTimingStruct->AddressSetupTime));
                    assert_param(IS_FL_EPSC_ADDRESS_HOLD_TIME(EPSC_InitStruct->WriteTimingStruct->AddressHoldTime));
                    assert_param(IS_FL_EPSC_DATASETUP_TIME(EPSC_InitStruct->WriteTimingStruct->DataSetupTime));
                    assert_param(IS_FL_EPSC_NWTR_TURNAROUND_TIME(EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration));
                    assert_param(IS_FL_EPSC_NWTR_ACCESS_MODE(EPSC_InitStruct->WriteTimingStruct->AccessMode));
                    /**/
                    FL_EPSC_WriteNWTR3_AddressSetState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressSetupTime);
                    /**/
                    FL_EPSC_WriteNWTR3_AddressHoldState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressHoldTime);
                    /**/
                    FL_EPSC_WriteNWTR3_DataState(EPSC, EPSC_InitStruct->WriteTimingStruct->DataSetupTime);
                    /**/
                    FL_EPSC_SetNWTR3_BusTurnaroundCycle(EPSC, EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration);
                    /**/
                    FL_EPSC_SetNWTR3_ExtendedMode(EPSC, EPSC_InitStruct->WriteTimingStruct->AccessMode);
                }
                FL_EPSC_EnableNCR3_MemoryBank(EPSC);
                status = FL_PASS;
                break;
            }
            case FL_EPSC_BANK1_NORSRAM4:
            {
                /**/
                if(EPSC_InitStruct->DataAddressMux)
                {
                    FL_EPSC_EnableNCR4_DataAddressMux(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_DataAddressMux(EPSC);
                }
                /**/
                FL_EPSC_SetNCR4_MemoryType(EPSC, EPSC_InitStruct->MemoryType);
                /**/
                FL_EPSC_SetNCR4_MemoryBusWidth(EPSC, EPSC_InitStruct->MemoryDataWidth);
                /**/
                if(EPSC_InitStruct->BurstAccessMode)
                {
                    FL_EPSC_EnableNCR4_BurstMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_BurstMode(EPSC);
                }
                /*burst*/
                FL_EPSC_SetNCR4_writeBurstMode(EPSC, EPSC_InitStruct->WriteBurst);
                /*wait*/
                if(EPSC_InitStruct->WaitSignal)
                {
                    FL_EPSC_EnableNCR4_WaitMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_WaitMode(EPSC);
                }
                /*wait*/
                if(EPSC_InitStruct->AsynchronousWait)
                {
                    FL_EPSC_EnableNCR4_AsynchronousWait(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_AsynchronousWait(EPSC);
                }
                /*wait*/
                FL_EPSC_SetNCR4_WaitPolarity(EPSC, EPSC_InitStruct->WaitSignalPolarity);
                /*wait*/
                FL_EPSC_SetNCR4_WaitTimingMode(EPSC, EPSC_InitStruct->WaitSignalActive);
                /**/
                if(EPSC_InitStruct->WriteOperation)
                {
                    FL_EPSC_EnableNCR4_WriteMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_WriteMode(EPSC);
                }
                /**/
                if(EPSC_InitStruct->ExtendedMode)
                {
                    FL_EPSC_EnableNCR4_ExtendedMode(EPSC);
                }
                else
                {
                    FL_EPSC_DisableNCR4_ExtendedMode(EPSC);
                }
                /**/
                FL_EPSC_WriteNTR4_AddressSetState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime);
                /**/
                FL_EPSC_WriteNTR4_AddressHoldState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime);
                /**/
                FL_EPSC_WriteNTR4_DataState(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime);
                /**/
                FL_EPSC_SetNTR4_BusTurnaroundCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration);
                /*EPSC_CLK*/
                FL_EPSC_SetNTR4_ClkPerscale(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision);
                /**/
                FL_EPSC_SetNTR4_DataLatencyCycle(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->DataLatency);
                /**/
                FL_EPSC_SetNTR4_ExtendedMode(EPSC, EPSC_InitStruct->ReadWriteTimingStruct->AccessMode);
                if(EPSC_InitStruct->ExtendedMode == FL_ENABLE)
                {
                    assert_param(IS_FL_EPSC_ADDRESS_SETUP_TIME(EPSC_InitStruct->WriteTimingStruct->AddressSetupTime));
                    assert_param(IS_FL_EPSC_ADDRESS_HOLD_TIME(EPSC_InitStruct->WriteTimingStruct->AddressHoldTime));
                    assert_param(IS_FL_EPSC_DATASETUP_TIME(EPSC_InitStruct->WriteTimingStruct->DataSetupTime));
                    assert_param(IS_FL_EPSC_NWTR_TURNAROUND_TIME(EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration));
                    assert_param(IS_FL_EPSC_NWTR_ACCESS_MODE(EPSC_InitStruct->WriteTimingStruct->AccessMode));
                    /**/
                    FL_EPSC_WriteNWTR4_AddressSetState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressSetupTime);
                    /**/
                    FL_EPSC_WriteNWTR4_AddressHoldState(EPSC, EPSC_InitStruct->WriteTimingStruct->AddressHoldTime);
                    /**/
                    FL_EPSC_WriteNWTR4_DataState(EPSC, EPSC_InitStruct->WriteTimingStruct->DataSetupTime);
                    /**/
                    FL_EPSC_SetNWTR4_BusTurnaroundCycle(EPSC, EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration);
                    /**/
                    FL_EPSC_SetNWTR4_ExtendedMode(EPSC, EPSC_InitStruct->WriteTimingStruct->AccessMode);
                }
                FL_EPSC_EnableNCR4_MemoryBank(EPSC);
                status = FL_PASS;
                break;
            }
            default:
                status = FL_FAIL;
        }
    }

    return status;
}

/**
  * @brief   EPSC_InitStruct 
  * @param  EPSC_InitStruct  @ref EPSC_NORSRAM_InitTypeDef 
  *
  * @retval None
  */
void FL_EPSC_NORSRAM_StructInit(EPSC_NORSRAM_InitTypeDef *EPSC_InitStruct)
{
    if(EPSC_InitStruct != NULL)
    {
        EPSC_InitStruct->NSBank = FL_EPSC_BANK1_NORSRAM4;
        EPSC_InitStruct->DataAddressMux = FL_DISABLE;
        EPSC_InitStruct->MemoryType = FL_EPSC_NCR_MEMORY_TYPE_SRAM;
        EPSC_InitStruct->MemoryDataWidth = FL_EPSC_NCR_MEMORY_WIDTH_16B;
        EPSC_InitStruct->BurstAccessMode = FL_DISABLE;
        EPSC_InitStruct->WriteBurst = FL_DISABLE;
        EPSC_InitStruct->WaitSignal = FL_DISABLE;
        EPSC_InitStruct->AsynchronousWait = FL_DISABLE;
        EPSC_InitStruct->WaitSignalPolarity = FL_EPSC_NCR_POLARITY_LOW;
        EPSC_InitStruct->WaitSignalActive = FL_EPSC_NCR_ACTIVE_STATE_BEFORE;
        EPSC_InitStruct->WriteOperation = FL_ENABLE;
        EPSC_InitStruct->ExtendedMode = FL_ENABLE;

        EPSC_InitStruct->ReadWriteTimingStruct->AddressSetupTime = 0xFF;
        EPSC_InitStruct->ReadWriteTimingStruct->AddressHoldTime = 0xFF;
        EPSC_InitStruct->ReadWriteTimingStruct->DataSetupTime = 0xFF;
        EPSC_InitStruct->ReadWriteTimingStruct->BusTurnAroundDuration = FL_EPSC_NTR_BUS_TRUNAROUND_15CLK;
        EPSC_InitStruct->ReadWriteTimingStruct->CLKDivision = FL_EPSC_NTR_CLK_DIV16;
        EPSC_InitStruct->ReadWriteTimingStruct->DataLatency = FL_EPSC_NTR_DATA_LATENCY_17CLK;
        EPSC_InitStruct->ReadWriteTimingStruct->AccessMode = FL_EPSC_NTR_EXTMOD_MODE_A;

        EPSC_InitStruct->WriteTimingStruct->AddressSetupTime = 0xFF;
        EPSC_InitStruct->WriteTimingStruct->AddressHoldTime = 0xFF;
        EPSC_InitStruct->WriteTimingStruct->DataSetupTime = 0xFF;
        EPSC_InitStruct->WriteTimingStruct->BusTurnAroundDuration = FL_EPSC_NWTR_BUS_TRUNAROUND_15CLK;
        EPSC_InitStruct->WriteTimingStruct->AccessMode = FL_EPSC_NWTR_EXTMOD_MODE_A;

    }
}

/**
  * @}
  */

#endif /* FL_EPSC_DRIVER_ENABLED */

/**
  * @}
  */

/**
  * @}
  */

/********************** (C) COPYRIGHT Fudan Microelectronics **** END OF FILE ***********************/
