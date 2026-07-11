// Encoding: UTF-8
/*
FM33FK5 48K RAM  256K FLASH
*system_fm33fk5xx.c �?已配置Icache和IDWT等，默�?�关�?
*GPTIM0 用于定时�?�?
*GPTIM1 用于Delay
*BSTIM16 用于WAV DAC采样率控�?
*Helix MP3 DECODE MUST ENABLE OPTIMAZATION o1;
-Lyrinc
*/

// #define USE_FREERTOS 1  // �?�? FreeRTOS
#define USE_FREERTOS 0 // 关闭 FreeRTOS，使�? while �?�?

#include "main.h"
#include "MP3.h"

#if USE_FREERTOS
#include "FreeRTOS.h"
#include "task.h"
TaskHandle_t KeyTouchTask_Handle = NULL;
TaskHandle_t GUITask_Handle = NULL;
#endif

#if USE_FREERTOS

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
		Key_Handler();
		Scan_Handler();
		FT6336_Scan();
		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

void vGUITask(void *pvParameters)
{
	(void)pvParameters;

	while (1)
	{
		Event_CallBack(displaymode, currnet_song_page, index, is_play, x_pos1);
		vTaskDelay(pdMS_TO_TICKS(100));
	}
}

void CreateTask(void)
{
	xTaskCreate(
		vGUITask,
		"GUI",
		1024,
		NULL,
		1,
		&GUITask_Handle);
	xTaskCreate(
		vKeyTouchTask,
		"Key_Touch",
		128,
		NULL,
		1,
		&KeyTouchTask_Handle);
	xTaskCreate(
		vDEBUGTask,
		"DEBUG",
		configMINIMAL_STACK_SIZE,
		NULL,
		4,
		NULL);
}

#endif // USE_FREERTOS

int main(void)
{
	MF_Clock_Init();
	FL_Init();
	FL_DelayMs(200);

	UARTx_Init(UART0, 115200); // PF0-RX PF1-TX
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

	GPTIM0_Init(72 - 1, 1000 - 1);
	LED_Init();
	Key_Init();
	PAM8403_Init();
	LCD_Init();
	TP_Init();
	FF_Init();
	GUI_Init();

#if USE_FREERTOS
	CreateTask();
	vTaskStartScheduler();
#else
	while (1)
	{
		static uint32_t tick_500ms = 0;
		uint32_t now = HAL_GetTick();
		if (now - tick_500ms >= 500)
		{
			tick_500ms = now;
			printf("System Running\r\n");
		}
		
		Scan_Handler();
		FT6336_Scan();
		Event_CallBack(displaymode, currnet_song_page, index, is_play, x_pos1);
		WAV_Play_Process_Loop();
		MP3_Play_Process();
	}
#endif
}
extern uint32_t ticks;
// 1ms isr
void GPTIM0_IRQHandler(void)
{
	ticks++;
	Key_Handler();
	LED_Handler();
	WAV_Handler();//处理录音时长
	
	FL_GPTIM_ClearFlag_Update(GPTIM0);
	FL_IWDT_ReloadCounter(IWDT);
}


static FIL file;
FRESULT res;
char Song_name[30] = "music/Sophis~1";
char s_mp3[30] = {0};
char s_wav[30] = {0};
void Key_Handler(void)
{
	Key_Scan(&Key1);
	Key_Scan(&Key2);
	Key_Scan(&Key3);
	Key_Scan(&Key4);
	if (Key1.flag_short_pressed)
	{
		Key1.flag_short_pressed = 0;
		WAV_Record(5000);
	}
	if (Key2.flag_long_pressed)
	{
		Key2.flag_long_pressed = 0;
		FF_Delete_Dir("0:/Record");
	}
	if (Key2.flag_short_pressed)
	{
		Key2.flag_short_pressed = 0;

		uint16_t file_num = 0;
		char newfilename[32] = {"0:/Record"};
		FF_search_files(newfilename, ".wav", &file_num);
		if (file_num)
		{
			sprintf(newfilename, "%s/%d.wav", "0:/Record", file_num - 1);
			WAV_Play(newfilename);
		}
	}
	if (Key3.flag_short_pressed)
	{
		Key3.flag_short_pressed = 0;
		res = f_open(&file, strcat(strcat(s_mp3, Song_name), ".mp3"), FA_READ);
		if (res != FR_OK)
		{
			printf("f_open failed %d \\r\n", res);
		}
		MP3_Play_Start(&file);
	}
	if (Key4.flag_short_pressed)
	{
		Key4.flag_short_pressed = 0;
		res = f_open(&file, strcat(strcat(s_mp3, Song_name), ".mp3"), FA_READ);
		if (res != FR_OK)
		{
			printf("f_open failed %d \\r\n", res);
		}
		MP3_Play_Start(&file);
		memset(s_mp3, 0x00, 30);
	}
}
