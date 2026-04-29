#include "fm33fk5xx_fl.h"

#include <stdint.h>

#pragma pack(push, 1) // 1字节对齐，确保无填充

// 文件头
typedef struct
{
    uint16_t bfType;      // 文件标识符，必须为 'BM'，即 0x4D42
    uint32_t bfSize;      // 文件总大小（字节）
    uint16_t bfReserved1; // 保留，必须为0
    uint16_t bfReserved2; // 保留，必须为0
    uint32_t bfOffBits;   // 像素数据偏移地址（从文件开头算起）
} BITMAPFILEHEADER;

// DIB信息头（Windows V3格式，40字节）
typedef struct
{
    uint32_t biSize;         // 该结构体大小（应为40）
    int32_t biWidth;         // 图像宽度（像素）
    int32_t biHeight;        // 图像高度（像素）（正值：底->顶；负值：顶->底）
    uint16_t biPlanes;       // 色彩平面数（固定为1）
    uint16_t biBitCount;     // 每像素位数（1, 4, 8, 16, 24, 32）
    uint32_t biCompression;  // 压缩类型（0=BI_RGB无压缩）
    uint32_t biSizeImage;    // 图像数据大小（可为0，表示未压缩）
    int32_t biXPelsPerMeter; // 水平分辨率（像素/米）
    int32_t biYPelsPerMeter; // 垂直分辨率（像素/米）
    uint32_t biClrUsed;      // 调色板颜色数量（0表示最大值）
    uint32_t biClrImportant; // 重要颜色数（0表示全部重要）
} BITMAPINFOHEADER;

#pragma pack(pop) // 恢复默认对齐方式

typedef struct
{
    uint16_t biBitCount;
    uint32_t width;
    uint32_t height;
    uint32_t offset;

}BMP_INFO;

void IMG_Show_BMP(const char *path, uint16_t cx, uint16_t cy);
void IMG_Show_JPEG(const char *filepath,uint8_t scale,uint16_t cx, uint16_t cy);