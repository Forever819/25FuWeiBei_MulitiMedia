#include "HAL_ADC.h"


static uint8_t GetAVREFSample_POLL(uint32_t *ADCRdresult)
{
    uint32_t counter = 0;
    uint32_t EOC_Flag;
    uint8_t State;
    FL_ADC_SetACQ0ChannelSelect(ADC, FL_ADC_ACQ_SELECT_CHANNEL_AVREF);

    FL_ADC_ClearFlag_EndOfConversion(ADC, FL_ADC_ACQ0);                                     //清标志
    FL_ADC_EnableACQ(ADC, FL_ADC_ACQ0);                                                     //启动ADC_ACQ
    FL_ADC_EnableACQSWConversion(ADC, FL_ADC_ACQ0);                                         //开始转换

    do
    {
        EOC_Flag = FL_ADC_IsActiveFlag_EndOfConversion(ADC, FL_ADC_ACQ0);
        counter++;
    } while((counter != 0xFFFFFFFFU) && (EOC_Flag == 0U));                              //等待转换完成

    if(EOC_Flag == 0x01U)
    {
        *ADCRdresult = FL_ADC_ReadACQ0ConversionData(ADC);                                  //获取采样值
        FL_ADC_DisableACQ(ADC, FL_ADC_ACQ0);                                            //启动ADC_ACQ
        State = 0;
    }
    else
    {
        State = 1 ;
    }
	
    return State;
}


static uint8_t GetTSSample_POLL(uint32_t *ADCRdresult)
{
    uint32_t counter = 0;
    uint32_t EOC_Flag;
    uint8_t State;
    FL_ADC_SetACQ0ChannelSelect(ADC, FL_ADC_ACQ_SELECT_CHANNEL_TS);
    FL_ADC_ClearFlag_EndOfConversion(ADC, FL_ADC_ACQ0);                                     //清标志
    FL_ADC_EnableACQ(ADC, FL_ADC_ACQ0);                                                     //启动ADC_ACQ
    FL_ADC_EnableACQSWConversion(ADC, FL_ADC_ACQ0);                                         //开始转换

    do
    {
        EOC_Flag = FL_ADC_IsActiveFlag_EndOfConversion(ADC, FL_ADC_ACQ0);
        counter++;
    } while((counter != 0xFFFFFFFFU) && (EOC_Flag == 0U));                              //等待转换完成

    if(EOC_Flag == 0x01U)
    {
        *ADCRdresult = FL_ADC_ReadACQ0ConversionData(ADC);                                  //获取采样值
        FL_ADC_DisableACQ(ADC, FL_ADC_ACQ0);                                            //启动ADC_ACQ
        State = 0;
    }
    else
    {
        State = 1 ;
    }
    return State;
}


float GetTS_POLL(void)
{
    uint32_t GetTSSample = 0, GetAVREFSample = 0;
    float GetTS = 0.00f;
    uint8_t GetTSample_State, GetAVREFSample_State;

    GetAVREFSample_State = GetAVREFSample_POLL(&GetAVREFSample);
    GetTSample_State = GetTSSample_POLL(&GetTSSample);
	
	
	
    if((GetAVREFSample != 0) && (GetAVREFSample_State == 0)  && (GetTSample_State == 0))
    {
		GetTS = ((GetTSSample*1.0/GetAVREFSample*1000)-688.5f)/2.55f;
    }
    // 转换结果
    return GetTS;
}
