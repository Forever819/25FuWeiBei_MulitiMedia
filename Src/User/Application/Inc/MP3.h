#include "ff.h"
#include "fm33fk5xx_fl.h"
#include "mp3dec.h"

typedef enum mp3_ERROR
{
	MP3_OK,
	MP3_SetFreq_ERR,
	MP3_NO_SYNC,
	MP3_FINISHED,
	MP3_DMA_ERR,
	MP3_BUSY,
	MP3_NEED_SYNC,
	MP3_UNDERFLOW,
	MP3_ERROR,
	MP3_DECODER_ERR,
	MP3_FR_ERR,
	
}MP3_RESULT;

typedef struct{
	uint32_t freq;
	uint16_t channels;
	uint32_t bit_rate;
	uint32_t f_size;
}mp3_info;

typedef enum{
	MP3_DAC_Out = 0,
	MP3_I2S_Out
}mp3_out_mode_e;

// MP3播放状态机
typedef enum
{
    MP3_STATE_IDLE = 0,
    MP3_STATE_INIT,
    MP3_STATE_PREPARE,
    MP3_STATE_PAUSE,
    MP3_STATE_PLAYING,
    MP3_STATE_STOPPING,
    MP3_STATE_ERROR
} MP3_PlayState_t;

// MP3播放上下文结构体
typedef struct
{
    FIL *f_mp3;
    HMP3Decoder mp3Decoder;
    MP3FrameInfo mp3info;

    uint8_t *phead;
    int buf_remain;
    int offset;
    volatile int current_buffer;
    int8_t prepare;

    MP3_PlayState_t state;
    MP3_RESULT last_error;

    // 统计信息
    uint32_t total_pcm_bytes;
    uint32_t decode_count;

    // 控制标志
    volatile uint8_t buffer_ready;
    volatile uint8_t stop_requested;

} MP3_PlayContext_t;


MP3_RESULT MP3_Play_Start(FIL *f_mp3);
MP3_RESULT MP3_Play_Process(void);
void MP3_Play_Pause(void);
void MP3_Play_Resume(void);
uint8_t MP3_Set_Out_Mode(mp3_out_mode_e mode);

#define MP3_HANDLE	{mp3_err_handle(); printf("%s,%d\r\n",__FILE__,__LINE__);}
#define BUFF_SIZE	 (3*1024)
#define ROOT_DIR_PATH   "0:/"



