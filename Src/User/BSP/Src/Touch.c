
#include "Touch.h"
#include "Touch_ft6336.h"
#include "HAL_I2C.h"
#include "stdio.h"

_m_tp_dev tp_dev=
{
	TP_Init,
	NULL,
	0,
	0,
 	0,	
};					
//默认为touchtype=0的数据.
 
uint8_t TP_Init(void)
{		
	I2C1_Init();	    		   
	if(FT6336_Init())
	{
		printf("Touch Init Failed\r\n");
		return 1;
	}
	tp_dev.scan=FT6336_Scan;	//扫描函数指向GT911触摸屏扫描
	printf("Touch Init Success!\r\n");
	return 0;
}


