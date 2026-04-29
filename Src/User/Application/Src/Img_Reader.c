#include "Img_Reader.h"
#include "tjpgd.h"
#include "ff.h"

#include "LCD.h"

#define MAX_BMP_W LCD_W
#define MAX_BMP_H LCD_H
#define MAX_ROW_BYTES ((MAX_BMP_W * 4 + 3) / 4 * 4)
volatile static BMP_INFO bmp_info;

uint8_t Check_BMP(const char *path)
{
    FIL file;
    UINT br;
    BITMAPFILEHEADER fileHeader;
    BITMAPINFOHEADER infoHeader;
    f_open(&file, path, FA_READ);

    // 读取前54字节
    f_read(&file, &fileHeader, sizeof(fileHeader), &br);
    f_read(&file, &infoHeader, sizeof(infoHeader), &br);

    // 检查合法性
    if (fileHeader.bfType != 0x4D42)
    {
        printf("Invalid BMP file\r\n");
        return 1;
    }

    bmp_info.height = infoHeader.biHeight;
    bmp_info.width = infoHeader.biWidth;
    bmp_info.biBitCount = infoHeader.biBitCount;
    bmp_info.offset = fileHeader.bfOffBits;

    if (bmp_info.width > MAX_BMP_W || bmp_info.height > MAX_BMP_H - 40) // 40是UI顶部
    {
        printf("BMP size too large\r\n");
        return 2;
    }

    // printf("\r\nBMP INFO\r\n");
    // printf("Width :%d\r\n", bmp_info.width);
    // printf("Height:%d\r\n", bmp_info.height);
    // printf("BitCnt:%d\r\n", bmp_info.biBitCount);
    // printf("Offset:%d\r\n", bmp_info.offset);

    f_close(&file);
    return 0;
}

void IMG_Show_BMP(const char *path, uint16_t cx, uint16_t cy)
{
    FIL file;
    UINT br;
    uint8_t line_buf[MAX_ROW_BYTES];
    // A buffer to hold the 16-bit color data for one row
    uint16_t color565_line[LCD_W];

    Check_BMP(path);
    f_open(&file, path, FA_READ);

    uint32_t start_x, start_y;
    start_x = cx - bmp_info.width / 2;
    start_y = cy - bmp_info.height / 2;

    // Set the LCD window once before the main loop
    LCD_SetWindows(start_x, start_y, start_x + bmp_info.width - 1, start_y + bmp_info.height - 1);

    for (int y = 0; y < bmp_info.height; y++)
    {
        uint32_t row_bytes = ((bmp_info.width * bmp_info.biBitCount + 31) / 32) * 4;
        uint32_t pos = bmp_info.offset + (bmp_info.height - 1 - y) * row_bytes;
        f_lseek(&file, pos);
        f_read(&file, line_buf, row_bytes, &br);

        // Convert the entire row of 24-bit data to 16-bit data
        for (int x = 0; x < bmp_info.width; x++)
        {
            uint8_t b = line_buf[x * 3];
            uint8_t g = line_buf[x * 3 + 1];
            uint8_t r = line_buf[x * 3 + 2];
            color565_line[x] = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
        }
        LCD_Fill_Color_Fast_No_Window(start_x, start_y + y, start_x + bmp_info.width - 1, start_y + y, color565_line);
    }

    f_close(&file);

}

//jpg

volatile static int16_t jpeg_x_offset = 0; 
volatile static int16_t jpeg_y_offset = 0; 
volatile static uint8_t jpeg_scale = 0; 

size_t JPEG_input_func(JDEC *jd, uint8_t *buf, size_t len)
{
    FIL *fp = (FIL *)jd->device;
    UINT br;

    if (f_read(fp, buf, len, &br) != FR_OK)
        return 0;

    return br;
}

int JPEG_output_func(JDEC *jd, void *bitmap, JRECT *rect)
{
    uint16_t i, j, height, width;
    uint16_t *p = (uint16_t *)bitmap;
    height = rect->bottom - rect->top + 1;
    width = rect->right - rect->left + 1;
    // 偏移 rect 区域
    uint16_t x0 = rect->left + jpeg_x_offset;
    uint16_t y0 = rect->top + jpeg_y_offset;
    uint16_t x1 = rect->right + jpeg_x_offset;
    uint16_t y1 = rect->bottom + jpeg_y_offset;

    LCD_SetWindows(x0, y0, x1, y1);
    LCD_Fill_Color_Fast_No_Window(x0, y0, x1, y1,p);
    return 1;
}

static uint16_t my_pow(uint16_t x, uint16_t y){
    uint16_t ret = 1;
    while(y--){
        ret *= x;
    }
    return ret;
}

static void show_jpeg(const char *filepath)
{
    FIL file;
    JDEC jd;
    UINT work_area_size = 4096;
    BYTE work[4096]; // 存放解码器的内部状态（Huffman 表、量化表、MCU 缓冲等）
    BYTE input_buf[512]; // input_func 每次从 SD 卡读取 JPEG 数据时，会先读取到这个缓冲区 大小等于sd一次存储的最大

    if (f_open(&file, filepath, FA_READ) != FR_OK)
    {
        printf("JPEG fatfs打开失败\n");
        return;
    }

    JRESULT res = jd_prepare(&jd, JPEG_input_func, work, work_area_size, &file);
    if (res != JDR_OK)
    {
        printf("JPEG 准备失败%d\n", res);
        f_close(&file);
        return;
    }

    jpeg_x_offset =jpeg_x_offset-(jd.width/(my_pow(2,jpeg_scale+1)));
    jpeg_y_offset =jpeg_y_offset-(jd.height/(my_pow(2,jpeg_scale+1)));
    
    jd_decomp(&jd, JPEG_output_func, jpeg_scale);
    
    f_close(&file);
}

void IMG_Show_JPEG(const char *filepath,uint8_t scale,uint16_t cx, uint16_t cy)
{
    jpeg_y_offset=cy;
    jpeg_x_offset=cx;
    jpeg_scale = scale;
    show_jpeg(filepath);
}

