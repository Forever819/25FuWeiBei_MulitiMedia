#define __MYFATFS_H
#include "ff.h"
#include "stdint.h"
#pragma pack(push, 1)
typedef struct
{
  char ChunkID[4]; // "RIFF"
  uint32_t ChunkSize;
  char Format[4];      // "WAVE"
  char Subchunk1ID[4]; // "fmt "
  uint32_t Subchunk1Size;
  uint16_t AudioFormat;
  uint16_t NumChannels;
  uint32_t SampleRate;
  uint32_t ByteRate;
  uint16_t BlockAlign;
  uint16_t BitsPerSample;
  char Subchunk2ID[4]; // "data"或者其他Chunk ID 比如LIST
  uint32_t Subchunk2Size;
} WAVHeader;
#pragma pack(pop)

typedef struct
{
  char current_wav_path[64];
  uint32_t offset;
  uint32_t sample_freq;
  uint8_t is_wav_end;
  uint8_t is_stereo_wav;
  float duration;
} WAV_Info;

typedef enum Read_State
{
  WAV_Start,
  WAV_Processing,
  WAV_End,
} Read_State;

void FF_Init(void);
void FF_Unmout(void);
FRESULT FF_Delete_Dir(const char *path);
FRESULT FF_search_files(const char *path, const char *suffix, uint16_t *file_num);
void FF_WAV_Header_Set(WAVHeader *wavhead, uint32_t Chunksize, uint32_t SampleRate, uint32_t subchunk2size);
FRESULT FF_get_file_by_index(const char *path, const char *suffix, uint16_t index, char *filepath);
char *FF_get_file_ext_name(char *fn);
// WAV
void WAV_File_Close(void);
uint8_t FF_Read_WAV_Info(const char *filename, uint32_t *offset, float *duration, uint32_t *sample_freq, uint8_t *is_stereo_wav);
uint8_t FF_Read_WAV_PCM_Data(const char *wav_name, uint8_t *buffer,
                             uint32_t offset, uint32_t btr, uint8_t is_play_start,
                             uint8_t *is_wav_end);
void FF_Read_WAV_PCM_Data_ISR(uint8_t *buffer, uint32_t btr, uint8_t *is_wav_end);
void FF_Delete_File(const char *dir_path, const char *filename);
extern WAV_Info g_current_wav_info;
extern FIL g_hzk_fp;