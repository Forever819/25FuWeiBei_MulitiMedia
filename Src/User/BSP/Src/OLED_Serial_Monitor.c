#include "OLED_SERIAL_MONITOR.h"
#include "OLED.h"
#include "string.h"

extern uint8_t OLED_DisplayBuf[8][128];

#define OLED_WIDTH 128
#define OLED_HEIGHT 64

#define RING_BUFFER_SIZE 256 // 缓冲区大小，可根据需要修改
typedef struct
{
	uint8_t buffer[RING_BUFFER_SIZE]; // 存储空间
	uint16_t head;					  // 写指针
	uint16_t tail;					  // 读指针
} RingBuffer;

static RingBuffer OLED_Printf_Buffer;

void RingBuffer_Init(RingBuffer *rb)
{
	rb->head = 0;
	rb->tail = 0;
}

uint8_t RingBuffer_IsEmpty(RingBuffer *rb)
{
	return rb->head == rb->tail;
}

uint8_t RingBuffer_IsFull(RingBuffer *rb)
{
	return ((rb->head + 1) % RING_BUFFER_SIZE) == rb->tail;
}

uint8_t RingBuffer_Put(RingBuffer *rb, uint8_t data)
{
	if (RingBuffer_IsFull(rb))
	{
		return 1; // 写入失败，缓冲区满
	}

	rb->buffer[rb->head] = data;
	rb->head = (rb->head + 1) % RING_BUFFER_SIZE;
	return 0; // 写入成功
}

void RingBuffer_ForcePut(RingBuffer *rb, uint8_t data)
{
	if (RingBuffer_IsFull(rb)) {
		rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE; // 丢掉旧的
	}
	rb->buffer[rb->head] = data;
	rb->head = (rb->head + 1) % RING_BUFFER_SIZE;
}

uint8_t RingBuffer_Get(RingBuffer *rb, uint8_t *data)
{
	if (RingBuffer_IsEmpty(rb))
	{
		return 1; // 读取失败，缓冲区空
	}

	*data = rb->buffer[rb->tail];
	rb->tail = (rb->tail + 1) % RING_BUFFER_SIZE;
	return 0; // 读取成功
}

void myfputc_cb(int ch)
{
	RingBuffer_ForcePut(&OLED_Printf_Buffer, ch);

}

void OLED_Printf_Buffer_Init()
{
    RingBuffer_Init(&OLED_Printf_Buffer);
}

void OLED_Printf_Buffer_Proces()
{
	static uint8_t ch, oled_cursor_x = 0, oled_cursor_y = 0;

	if (RingBuffer_Get(&OLED_Printf_Buffer, &ch))
		return;
	// 处理控制字符
	if (ch == '\r')
	{
		oled_cursor_x = 0;
	}
	if (ch == '\n')
	{
		oled_cursor_y += 8;
	}

	if (ch != '\n' && ch != '\r')
	{ // 将ch放入指定oled显示缓存位置
		OLED_ShowChar(oled_cursor_x, oled_cursor_y, ch, OLED_6X8);
		oled_cursor_x += 6;
	}
	if (oled_cursor_x >= OLED_WIDTH)
	{
		oled_cursor_y += 8;
	}
	// 如果已经到了屏幕右下角,则整体向上移动缓存
	if ((oled_cursor_y >= OLED_HEIGHT && oled_cursor_x == 0)||(oled_cursor_y >= OLED_HEIGHT && oled_cursor_x >= OLED_WIDTH))
	{
		for (uint8_t i = 1; i < 8; i++)
		{
			memcpy(OLED_DisplayBuf[i - 1], OLED_DisplayBuf[i], OLED_WIDTH);
		}
		// 清空最后一行
		memset(OLED_DisplayBuf[7], 0x00, OLED_WIDTH);
		OLED_Update();
		oled_cursor_x = 0;
		oled_cursor_y = 56;
	}
	else if (oled_cursor_x >= OLED_WIDTH)
	{
		oled_cursor_x = 0;
		
	}
	else OLED_Update();
	
}