/*
FM33FK5 48K RAM  256K FLASH
*system_fm33fk5xx.c里有关于Icache和IDWT的配置，默认关闭
*GPTIM0 用于定时中断
*GPTIM1 用于Delay
*BSTIM16 用于WAV DAC采样率触发
-Lyrinc
*/

#include "main.h"
#include "MP3.h"
#include "FreeRTOS.h"
#include "Task.h"

TaskHandle_t KeyTouchTask_Handle = NULL;
TaskHandle_t GUITask_Handle = NULL;

void vDEBUGTask(void *pvParameters)
{
	(void)pvParameters;
	while (1)
	{
		UBaseType_t byte = uxTaskGetStackHighWaterMark(KeyTouchTask_Handle);
		printf("Remain %lu Bytes\r\n", byte * 4);
		vTaskDelay(pdMS_TO_TICKS(500));
	}
}

void vKeyTouchTask(void *pvParameters)
{
	(void)pvParameters;
	while (1)
	{
		// Handle Key Scan

		Key_Handler();
		// Handle TFTScan
		Scan_Handler();
		FT6336_Scan();

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

void vGUITask(void *pvParameters)
{
	(void)pvParameters; /* 防止编译器警告 */

	while (1)
	{

		Event_CallBack(displaymode, currnet_song_page, index, is_play, x_pos1);
		vTaskDelay(pdMS_TO_TICKS(100));
	}
}

void CreateTask(void)
{

	xTaskCreate(
		vGUITask,		/* 任务函数 */
		"GUI",			/* 任务名称 */
		1024,			/* 栈大小 */
		NULL,			/* 参数 */
		1,				/* 优先级 */
		&GUITask_Handle /* 任务句柄 */
	);
	xTaskCreate(
		vKeyTouchTask,		 /* 任务函数 */
		"Key_Touch",		 /* 任务名称 */
		128,				 /* 栈大小 */
		NULL,				 /* 参数 */
		1,					 /* 优先级 */
		&KeyTouchTask_Handle /* 任务句柄 */
	);
	xTaskCreate(
		vDEBUGTask,				  /* 任务函数 */
		"DEBUG",				  /* 任务名称 */
		configMINIMAL_STACK_SIZE, /* 栈大小 */
		NULL,					  /* 参数 */
		4,						  /* 优先级 */
		NULL					  /* 任务句柄 */
	);
}

int main(void)
{

	MF_Clock_Init();
	FL_Init();
	FL_DelayMs(200);

	UARTx_Init(UART0, 115200); // PF0-RX PF1-TX
	// Get Reset Case:
	if (FL_RMU_IsActiveFlag_NRSTN(RMU))
	{
		printf("-------------****-------------");
		printf("\r\n\r\nFM33 Reset by NRST\r\n\r\n");
		FL_RMU_ClearFlag_NRSTN(RMU);
	}
	else if (FL_RMU_IsActiveFlag_IWDTN(RMU))
	{
		printf("-------------****-------------");
		FL_RMU_ClearFlag_IWDTN(RMU);
	}
	printf("SystemCoreClock %d APB1 %u\r\n", SystemCoreClock, FL_CMU_GetAPB1ClockFreq());

	//	SysTick_Init_IRQ();
	GPTIM0_Init(10000 - 1, SystemCoreClock / 1000 / 1000 - 1);
	LED_Init();
	Key_Init();
	PAM8403_Init();
	LCD_Init();
	TP_Init();

	FF_Init();
	GUI_Init();

	CreateTask();
	vTaskStartScheduler();

	while (1)
	{

		WAV_Play_Process_Loop();
		MP3_Play_Process();
	}
}

// 1ms isr
void GPTIM0_IRQHandler(void)
{
	static uint32_t cnt1 = 0, cnt2 = 0, cnt3 = 0;
	FL_GPTIM_ClearFlag_Update(GPTIM0);
	FL_IWDT_ReloadCounter(IWDT);

	LED_Handler();
	WAV_Handler();
}

void Key_Handler(void)
{
	// static FIL file;
	// FRESULT res;
	// char Song_name[30] = "music/Sophis~1";
	// char s_mp3[30] = {0};
	// char s_wav[30] = {0};
	Key_Scan(&Key1);
	Key_Scan(&Key2);
	Key_Scan(&Key3);
	Key_Scan(&Key4);
	if (Key1.flag_short_pressed)
	{
		Key1.flag_short_pressed = 0;
		// WAV_Record(5000);
	}
	if (Key2.flag_long_pressed)
	{
		Key2.flag_long_pressed = 0;
		// FF_Delete_Dir("0:/Record");
	}
	if (Key2.flag_short_pressed)
	{
		Key2.flag_short_pressed = 0;

		// uint16_t file_num = 0;
		// char newfilename[32] = {"0:/Record"};
		// FF_search_files(newfilename, ".wav", &file_num);
		// if (file_num)
		// {
		// 	sprintf(newfilename, "%s/%d.wav", "0:/Record", file_num - 1);
		// 	WAV_Play(newfilename);
		// }
	}
	if (Key3.flag_short_pressed)
	{
		Key3.flag_short_pressed = 0;
		// WAV_Play(strcat(strcat(s_wav, Song_name), ".wav"));
		// memset(s_wav, 0x00, 30);
	}
	if (Key4.flag_short_pressed)
	{
		Key4.flag_short_pressed = 0;
		// res = f_open(&file, strcat(strcat(s_mp3, Song_name), ".mp3"), FA_READ);
		// if (res != FR_OK)
		// {
		// 	printf("f_open failed %d \\r\n", res);
		// }
		// MP3_Play_Start(&file);
		// memset(s_mp3, 0x00, 30);
	}
}

void vApplicationStackOverflowHook(
	TaskHandle_t xTask,
	char *pcTaskName)
{
	taskDISABLE_INTERRUPTS();
	printf("STACK OVER FLOW! %s\r\n", pcTaskName);
	for (;;)
		;
}
void vApplicationMallocFailedHook(void)
{
	taskDISABLE_INTERRUPTS();
	printf("MALLOC FAILED!\r\n");
	for (;;)
		;
}