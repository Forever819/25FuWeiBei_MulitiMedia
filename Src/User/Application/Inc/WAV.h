#ifndef  WAV_H
#define WAV_H

#include "fm33fk5xx_fl.h"

typedef enum{
    WAV_DEC_SW = 0,
    WAV_DEC_HW,
}WAV_DEC_MODE_e;

typedef enum{
    WAV_IDLE = 0,
    WAV_PLAYING,
    WAV_RECORDING,
}WAV_STATUS_e;

extern uint8_t WAV_Play(const char *wav_path);
extern void WAV_Play_Pause(void);
extern void WAV_Play_Resume(void);
extern void WAV_Record_Stop(void);
extern uint8_t WAV_Record_Start(void);
extern void WAV_Record(uint32_t time);
extern WAV_STATUS_e WAV_Get_Status(void);
extern void fill_wav_buffer(uint8_t buf_id);
extern void WAV_Handler(void);
extern void WAV_Play_Process_Loop(void);
uint8_t WAV_SetDecMode(WAV_DEC_MODE_e mode);


extern volatile uint8_t wav_buf0_need_fill;
extern volatile uint8_t wav_buf1_need_fill;
#endif