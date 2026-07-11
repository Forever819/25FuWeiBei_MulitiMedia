// Encoding: UTF-8
#include "myfatfs.h"
#include "stdio.h"
#include "string.h"
#include <ctype.h>

static FATFS SDCard;
static FIL current_wav_file;
FIL g_hzk_fp; 
WAV_Info  g_current_wav_info;
static int str_casecmp(const char *lhs, const char *rhs)
{
  unsigned char a;
  unsigned char b;

  while (*lhs != '\0' && *rhs != '\0')
  {
    a = (unsigned char)tolower((unsigned char)*lhs++);
    b = (unsigned char)tolower((unsigned char)*rhs++);
    if (a != b)
    {
      return (int)a - (int)b;
    }
  }

  a = (unsigned char)tolower((unsigned char)*lhs);
  b = (unsigned char)tolower((unsigned char)*rhs);
  return (int)a - (int)b;
}
/**
 * @brief FatFs初始化函数
 *
 * 该函数挂载SD卡文件系统。
 * 如果SD卡未正确挂载或文件打开失败，将打印错误信息。
 */
void FF_Init(void)
{
  FRESULT res;
  res = f_mount(&SDCard, "0:", 1);
  if (res != FR_OK)
  {
    printf("SD card mount failed\r\n");
    return;
  }
  else
    printf("FatFs Init Success\r\n");
	
	res = f_open(&g_hzk_fp,"/FONTS/HZK16",FA_READ);
	if(res != FR_OK)
	{
		printf("LCD HZKFONT failed %d \r\n",res);
	}
}

void FF_Unmout(void)
{
  FRESULT res;
  res = f_unmount("0:");
  if (res != FR_OK)
    printf("SD card unmount failed\r\n");
  else
    printf("SD card unmount success\r\n");
}


void FF_Delete_File(const char *dir_path, const char *filename)
{
	FRESULT res;
	DIR dir;
	FILINFO fno;
	char full_path[256];
	res = f_opendir(&dir, dir_path);
	if (res != FR_OK)
	{
		printf("f_opendir %s error %d\r\n", dir_path, res);
	}
	for (;;)
	{
		res = f_readdir(&dir, &fno);
		if (res != FR_OK || fno.fname[0] == 0)
			break; // 出错或读完
				   // 跳过 "." 和 ".."
		if (fno.fname[0] == '.' &&
			(fno.fname[1] == 0 || (fno.fname[1] == '.' && fno.fname[2] == 0)))
			continue;
		sprintf(full_path, "%s/%s", dir_path, fno.fname);
		if (strstr(full_path, filename))
			printf("full_path %s\r\n", full_path);
		else
		{
			printf("deleting %s\r\n", full_path);
			res = f_unlink(full_path);
			if (res != FR_OK)
			{
				printf("f_unlink %s error %d\r\n", full_path, res);
			}
		}
	}
}

FRESULT FF_Delete_Dir(const char *path)
{
    FRESULT res;
    FILINFO fno;
    DIR dir;
    char full_path[256]; // 根据需要调整

#if _USE_LFN
    fno.lfname = NULL; // 如果启用长文件名，可以配缓冲区
#endif
		printf("Deleting %s\r\n",path);
    // 打开目录
    res = f_opendir(&dir, path);
    if (res != FR_OK) return res;

    for (;;) {
        res = f_readdir(&dir, &fno);
        if (res != FR_OK || fno.fname[0] == 0) break; // 出错或读完

        // 跳过 "." 和 ".."
        if (fno.fname[0] == '.' && 
           (fno.fname[1] == 0 || (fno.fname[1] == '.' && fno.fname[2] == 0)))
            continue;

        // 组合完整路径
        sprintf(full_path, "%s/%s", path, fno.fname);

        if (fno.fattrib & AM_DIR) {
            // 递归删除子目录
            res = FF_Delete_Dir(full_path);
            if (res != FR_OK) break;
        } else {
            // 删除文件
            res = f_unlink(full_path);
            if (res != FR_OK) break;
        }
    }
    f_closedir(&dir);

    // 删除当前目录本身
    if (res == FR_OK) {
        res = f_unlink(path);
    }

    return res;
}

// 函数：检查文件名是否以特定后缀结尾（大小写不敏感）
static int has_suffix(const char *filename, const char *suffix)
{
  const char *dot = strrchr(filename, '.'); // 查找最后一个 '.'
  if (dot && *(dot + 1))
  {                                      // 确保有后缀
    return str_casecmp(dot, suffix) == 0; // 大小写不敏感比较后缀
  }
  return 0; // 无后缀或不匹配
}

// // 函数：搜索路径下特定后缀的文件
FRESULT FF_search_files(const char *path, const char *suffix, uint16_t *file_num)
{
  FRESULT res;
  DIR dir;
  FILINFO fno;
  static FILINFO fno_last;
  char full_path[256]; // 用于存储完整路径

  // 打开目录
  res = f_opendir(&dir, path);
  if (res != FR_OK)
  {
    printf("Failed to open directory: %s, error: %d\n", path, res);
    return res;
  }

  // 遍历目录
  while (1)
  {
    res = f_readdir(&dir, &fno);
    if (res != FR_OK || fno.fname[0] == 0)
    { // 读取失败或目录结束
      break;
    }

    // 跳过目录（只处理文件）
    if (!(fno.fattrib & AM_DIR))
    {
      // 检查文件后缀
      if (has_suffix(fno.fname, suffix))
      {
        // 构造完整路径
        snprintf(full_path, sizeof(full_path), "%s/%s", path, fno.fname);
        *file_num += 1;
        
        // 在这里可以添加对文件的其他操作，例如打开、读取等
      }
    }
  }

  // 关闭目录
  f_closedir(&dir);
	printf("Found %d %s file\r\n", *file_num,suffix);
  return res;
}


FRESULT FF_get_file_by_index(const char *path, const char *suffix, uint16_t index, char *filepath)
{
  FRESULT res;
  DIR dir;
  FILINFO fno;
  char full_path[256]; // 用于存储完整路径
  uint16_t file_index = 0;
  // 打开目录
  res = f_opendir(&dir, path);
  if (res != FR_OK)
  {
    printf("Failed to open directory: %s, error: %d\n", path, res);
    return res;
  }
  // 遍历目录
  while (1)
  {
    res = f_readdir(&dir, &fno);
    if (res != FR_OK || fno.fname[0] == 0)
    { // 读取失败或目录结束
      break;
    }

    // 跳过目录（只处理文件）
    if (!(fno.fattrib & AM_DIR))
    {
			
      // 检查文件后缀
      if (has_suffix(fno.fname, suffix))
      {
				
        if (file_index == index)
        {
					// 构造完整路径
          snprintf(full_path, sizeof(full_path), "%s/%s", path, fno.fname);
          strncpy(filepath, full_path, 256 - 1);
          filepath[256 - 1] = '\0';
					return 0;
        }
				
	        file_index++;
      }
    }
  }

  // 关闭目录
  f_closedir(&dir);
  return 1;
}



// 函数返回指向下一个文件名的指针，或者在遍历结束时返回 NULL
char *FF_get_next_file(const char *path, const char *suffix)
{
  static DIR dir;
  static FILINFO fno;
  static char full_path[256];
  static FRESULT res = FR_OK;
  static int first_call = 1;

  // 第一次调用时打开目录
  if (first_call)
  {
    res = f_opendir(&dir, path);
    if (res != FR_OK)
    {
      return NULL;
    }
    first_call = 0;
  }

  // 循环读取下一个文件
  while (1)
  {
    res = f_readdir(&dir, &fno);
    if (res != FR_OK || fno.fname[0] == 0)
    {
      // 遍历结束或出错，关闭目录并重置状态
      f_closedir(&dir);
      first_call = 1;
      return NULL;
    }

    if (!(fno.fattrib & AM_DIR) && has_suffix(fno.fname, suffix))
    {
      // 找到文件，构造完整路径并返回
      snprintf(full_path, sizeof(full_path), "%s/%s", path, fno.fname);
      return full_path; // 返回静态缓冲区的指针
    }
  }
}


// find a file's extension
char *FF_get_file_ext_name(char *fn)
{
  char *exn;
  int slen = 0;
  slen = strlen(fn);
  while (fn[slen] != '.' && slen-- > 0)
    ;
  exn = fn + slen + 1;
  return exn;
}

// copy a file's first name
char *FF_get_file_first_name(char *ffname, const char *fn, uint16_t len)
{
  int i = 0;
  for (; fn[i] != '.' && fn[i] != 0; i++)
    ;
  if (i < len)
    memcpy(ffname, fn, i);
  else
    memcpy(ffname, fn, len);
  ffname[i] = '\0';
  return ffname;
}


void FF_WAV_Header_Set(WAVHeader *wavhead, uint32_t Chunksize, uint32_t SampleRate, uint32_t subchunk2size)
{
  memcpy(wavhead->ChunkID, "RIFF", 4);         /* RIFF" */
  wavhead->ChunkSize = Chunksize;              /* 还未确定,最后需要计算 */
  memcpy(wavhead->Format, "WAVE", 4);          /* "WAVE" */
  memcpy(wavhead->Subchunk1ID, "fmt ", 4);     /* "fmt " */
  wavhead->Subchunk1Size = 16;                 /* 大小为16个字节 */
  wavhead->AudioFormat = 0x01;                 /* 0x01,表示PCM; 0x00,表示IMA ADPCM */
  wavhead->NumChannels = 2;                    /* 双声道 */
  wavhead->SampleRate = SampleRate;            /* 采样速率 */
  wavhead->ByteRate = wavhead->SampleRate * 4; /* 字节速率=采样率*通道数*(ADC位数/8) */
  wavhead->BlockAlign = 4;                     /* 块大小=通道数*(ADC位数/8) */
  wavhead->BitsPerSample = 16;                 /* 16位PCM */
  memcpy(wavhead->Subchunk2ID, "data", 4);     /* "data" */
  wavhead->Subchunk2Size = subchunk2size;      /* 数据大小,还需要计算 */
}

// 服务WAV
/**
 * @brief 读取 WAV 文件信息
 *
 * @param filename 文件名
 * @param offset 数据偏移
 * @param duration 播放时长
 * @return uint8_t 0 成功，非0 失败
 */
uint8_t FF_Read_WAV_Info(const char *filename, uint32_t *offset, float *duration,
                         uint32_t *sample_freq, uint8_t *is_stereo_wav)
{
  FIL file;
  FRESULT res;
  UINT br;
  WAVHeader header;
  uint32_t data_chunk_size = 0;
  // 打开文件
  res = f_open(&file, filename, FA_READ);
  if (res != FR_OK)
  {
    printf("File open failed: %d \r\n", res);
    return 1;
  }

  // 读取 WAV 头部
  res = f_read(&file, &header, sizeof(WAVHeader), &br);
  if (res != FR_OK || br != sizeof(WAVHeader))
  {
    printf("Read WAV head failed \r\n");
    f_close(&file);
    return 2;
  }

  // 检查文件标志
  if (strncmp(header.ChunkID, "RIFF", 4) != 0 ||
      strncmp(header.Format, "WAVE", 4) != 0)
  {
    printf("Invaild WAV header \r\n");
    f_close(&file);
    return 3;
  }

  *sample_freq = header.SampleRate; // 获取采样率
  *is_stereo_wav = header.NumChannels - 1;
  // printf("SampleRate:%d Hz\r\n", *sample_freq);
  // printf("Soundtrack:%d \r\n", header.NumChannels);
  // printf("Sounddepth:%d bit\r\n", header.BitsPerSample);

  if (memcmp(header.Subchunk2ID, "data", 4) == 0)
  {
    // 标准 WAV 文件
    *offset = sizeof(WAVHeader); // 数据偏移为 WAV 头部大小
    data_chunk_size = header.Subchunk2Size;
  }
  else
  {
    // 非标准 WAV 文件，需要跳过其他子块
    *offset = sizeof(WAVHeader) + header.Subchunk2Size;
    res = f_lseek(&file, *offset); // 定位到下一个子块
    if (res != FR_OK)
    {
      printf("Filed seek failed: %d \r\n", res);
      f_close(&file);
      return 4;
    }
    // 读取子块的ID
    res = f_read(&file, &header.Subchunk2ID, 8, &br);
    if (res != FR_OK || br != 8)
    {
      printf("Read data chunk failed \r\n");
      f_close(&file);
      return 5;
    }
    // 检查是否是data chunk
    if (memcmp(header.Subchunk2ID, "data", 4) == 0)
    {
      data_chunk_size = header.Subchunk2Size;
      *offset += 8; // 跳过 "data"
    }
    else
    {
      printf("Failed to find data chunk \r\n");
      return 6; // 怎么还不是 data chunk 我崩溃了:(
    }
  }

  *duration =
      (float)data_chunk_size / (header.SampleRate * header.NumChannels *
                                (header.BitsPerSample / 8)); // 计算播放时长
  // printf("Data offs:%d B \r\n", *offset);
  // printf("Data size:%.1f MB \r\n", data_chunk_size / 1024.0 / 1024.0);
  // printf("Duration :%.2f s \r\n", *duration);
  f_close(&file);
  return 0;
}


/**
 * @brief 读取 WAV PCM 数据
 *
 * @param wav_name 文件名
 * @param buffer 数据缓冲区
 * @param offset 数据偏移
 * @param btr 读取字节数
 * @param is_play_start 是否开始播放
 * @param is_wav_end WAV 文件是否结束标志
 * @return uint8_t 0 成功，非0 失败
 */
uint8_t FF_Read_WAV_PCM_Data(const char *wav_name, uint8_t *buffer,
                                uint32_t offset, uint32_t btr, uint8_t is_play_start,
                                uint8_t *is_wav_end)
{

  FRESULT res;
  UINT br;

  if (!is_play_start)
  { // 打开文件（只读模式）

    res = f_open(&current_wav_file, wav_name, FA_READ);
    if (res != FR_OK)
    {
      printf("File open failed: %d \r\n", res);
      return 1;
    }
    res = f_lseek(&current_wav_file, offset); // 定位到数据偏移
    if (res != FR_OK)
    {
      printf("File seek failed: %d \r\n", res);
      f_close(&current_wav_file);
      return 1;
    }
  }

  res = f_read(&current_wav_file, buffer, btr, &br);
  if (res != FR_OK)
  {
    printf("Filed read failed : %d \r\n", res);
    return 1;
  }

  if (br < btr)
  {
    *is_wav_end = 1; // 如果读取的字节数小于请求的字节数，表示文件结束
    printf("WAV current_wav_file end reached");
    res = f_close(&current_wav_file);
    if (res != FR_OK)
    {
      printf("File close failed: %d \r\n", res);
      return 1;
    }
  }

  return 0;
}

void WAV_File_Close(void)
{
  FRESULT res;
  res = f_close(&current_wav_file);
  if (res != FR_OK)
  {
    printf("File close failed: %d \r\n", res);
  }
}

/**
 * @brief 读取 WAV PCM 数据 中断服务
 *
 * @param buffer 数据缓冲区
 * @param btr 读取字节数
 * @param is_wav_end WAV 文件是否结束标志
 * @return uint8_t
 */
void FF_Read_WAV_PCM_Data_ISR(uint8_t *buffer, uint32_t btr,
                                 uint8_t *is_wav_end)
{
  FRESULT res;
  UINT br;
  res = f_read(&current_wav_file, buffer, btr, &br);
  if (res != FR_OK)*is_wav_end = 1;//提前结束
  *is_wav_end = (br < btr) ? 1 : 0;
}
