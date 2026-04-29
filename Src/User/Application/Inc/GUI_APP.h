#ifndef __GUI_APP_H
#define __GUI_APP_H
#include "fm33fk5xx_fl.h"
#include <stdint.h>
#include <stdbool.h>
#define MUSIC_PATH "0:/music"
#define PICTURE_PATH "0:/picture"
#define Song_Tile_Max_Length 64
#define MAX_PHOTOS 10
#define HEADER_HEIGHT 40
#define FOOTER_HEIGHT 20
#define LIST_ITEM_HEIGHT 45
#define MAX_SONGS_PER_PAGE 5
#define MAX_PHOTOS_PER_PAGE 5

// Structures
typedef struct
{
	char *title;
	char *artist;
	char *path;
	char *sep_pos; // ±£´æ·Ö¸ô·ûÎ»ÖÃ
	float duration;
} GUI_Song_t;

typedef struct
{
	const char *path;
} GUI_Pic_t;

typedef struct
{
	uint16_t x, y, width, height;
} GUI_TouchArea_t;

// Enums
typedef enum {
    Mainpage = 0,
    Music_List,
    Music_Play,
    Photo_List,
    Photo_Disp,
    Recorder,
    Recorder_List
} State;

// External variables - accessible from other files
extern State displaymode;
extern uint8_t coding_select;
extern uint8_t index, x_pos, x_pos1, currnet_song_page;
extern bool is_play, is_recording;

// Function declarations
void GUI_Init(void);

void Music_Player_UI(void);
void Music_List_UI(void);
void Music_Play_UI(uint8_t song_index);
void Photo_List_UI(void);
void Photo_Disp_UI(uint8_t photo_index);
void Music_Record_UI(void);


void Scan_Handler(void);
bool Event_CallBack(uint8_t mode, uint8_t page, uint8_t current_index, bool play, uint8_t progress_x);

#endif