// Encoding: GB-2312
#include "GUI_APP.h"

#include "IMG_Reader.h"
#include "LCD.h"

#include "Touch.h"
#include "WAV.h"
#include "mp3.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Global variables
static uint16_t song_count = 0, photo_count = 0;
static char song_title[256] = {"NULL"};
static char song_artist[256] = {"NULL"};
static char song_path[256] = {"NULL"};
static GUI_Song_t current_song = {
	.artist = song_artist,
	.title = song_title,
	.path = song_path,
};

static const GUI_TouchArea_t main_icons[] = {
	{60, 100, 50, 50},	// Music
	{130, 100, 70, 50}, // Photo
	{60, 170, 50, 50},	// Record
	{130, 170, 50, 50}	// Book
};

State displaymode = Mainpage;
uint8_t currnet_song_page = 1, song_page_max = 1;
uint8_t currnet_photo_page = 1, photo_page_max = 1;

uint8_t coding_select = 0; // 0 HW, 1 SW
uint8_t index = 0, x_pos = 30, x_pos1 = 30;
bool is_play = false, is_recording = false;

// Helper functions
static void draw_header(const char *title)
{
	LCD_Fill(0, 0, lcddev.width, HEADER_HEIGHT, BLUE);
	LCD_printf_center(10, WHITE, BLUE, 1, title);
}

static void draw_back_button()
{
	LCD_Fill(10, 5, 50, 35, List_BackGround_Color);
	LCD_printf(15, 12, BLACK, BLUE, 1, "????");
}
static void draw_coding_select_button()
{
	LCD_Fill(190, 5, 230, 35, List_BackGround_Color);
	if (!coding_select)
		// SW
		LCD_printf(200, 12, BLACK, List_BackGround_Color, 1, "SW");
	else
		// HW
		LCD_printf(200, 12, RED, List_BackGround_Color, 1, "HW");
}

static void draw_list_background()
{
	LCD_Fill(0, HEADER_HEIGHT, lcddev.width, lcddev.height, List_BackGround_Color);
}

static bool is_touch_in_area(const GUI_TouchArea_t *area)
{
	return (tp_dev.x[0] >= area->x && tp_dev.x[0] <= area->x + area->width &&
			tp_dev.y[0] >= area->y && tp_dev.y[0] <= area->y + area->height);
}

static bool is_back_button_pressed()
{
	GUI_TouchArea_t back_area = {10, 5, 40, 30};
	return is_touch_in_area(&back_area);
}

static bool is_coding_select_button_pressed()
{
	GUI_TouchArea_t area = {190, 5, 230, 35};
	return is_touch_in_area(&area);
}

static uint8_t get_list_item_index(uint16_t y_touch)
{
	if (y_touch < HEADER_HEIGHT || y_touch > 260)
		return 0xFF; // Invalid

	uint16_t relative_y = y_touch - 60; // Start of first item
	return relative_y / LIST_ITEM_HEIGHT;
}

// UI Functions
void Music_Player_UI()
{
	LCD_Clear(WHITE);

	// Header and footer
	LCD_Fill(0, 0, lcddev.width, FOOTER_HEIGHT, BLUE);
	LCD_Fill(0, lcddev.height - FOOTER_HEIGHT, lcddev.width, lcddev.height, BLUE);

	IMG_Show_BMP("/ICONS/music.bmp", main_icons[0].x + 25, main_icons[0].y + 25);
	IMG_Show_BMP("/ICONS/image.bmp", main_icons[1].x + 25, main_icons[1].y + 25);
	IMG_Show_BMP("/ICONS/recorder.bmp", main_icons[2].x + 25, main_icons[2].y + 25);
	IMG_Show_BMP("/ICONS/book.bmp", main_icons[3].x + 25, main_icons[3].y + 25);

	// Text
	const char *text = "MP3000";
	LCD_printf_center(2, WHITE, BLUE, 1, "%s", text);
	const char *text1 = "?????????";
	LCD_printf_center(300, WHITE, BLUE, 1, "%s", text1);
}
static void draw_photo_list(uint8_t start_index)
{
	char file_path[256];
	POINT_COLOR = BLUE;

	for (uint8_t i = start_index; i < start_index + MAX_PHOTOS_PER_PAGE; i++)
	{
		if (i >= photo_count)
			break;

		if (FF_get_file_by_index(PICTURE_PATH, ".jpg", i, file_path) != FR_OK)
		{
			if (FF_get_file_by_index(PICTURE_PATH, ".bmp", i, file_path) != FR_OK)
			{

				break;
			}
		}

		// y??????????????????
		uint16_t y_pos = 60 + (i - start_index) * LIST_ITEM_HEIGHT;

		LCD_printf(15, y_pos, BLACK, List_BackGround_Color, 0, "%d", i);
		LCD_printf(45, y_pos - 5, BLACK, List_BackGround_Color, 0, "%s", &file_path[11]);
	}
}
static void draw_song_list(uint8_t start_index, uint8_t count)
{

	GUI_Song_t song;
	char file_path[256];
	char *file_ext;
	int8_t song_ffname_pattern = 0; // 0 ????-???? 1????-???? 2????
	uint32_t offset, samplefreq;
	uint8_t is_stereo_wav;
	float duration = 0.0f;
	for (uint8_t i = start_index; i < 5 + start_index; i++)
	{
		uint16_t y_base = 60 + i % 5 * LIST_ITEM_HEIGHT;
		if (FF_get_file_by_index(MUSIC_PATH, ".wav", i, file_path))
		{
			if (FF_get_file_by_index(MUSIC_PATH, ".mp3", i, file_path))
				break;
		}
		// ????????????????? ???? ??????
		file_ext = FF_get_file_ext_name(file_path);
		if (file_ext != NULL && strcasecmp(file_ext, "wav") == 0)
		{
			FF_Read_WAV_Info(file_path, &offset, &duration, &samplefreq, &is_stereo_wav);
			song.duration = duration;
		}
		else if (file_ext != NULL && strcasecmp(file_ext, "mp3") == 0)
		{
			// mp3 to do
			song.title = file_path;
			song.artist = "NULL";
			song.duration = 0.0f;
		}

		// ????????????????????????????
		switch (song_ffname_pattern)
		{
		case 0:
			song.sep_pos = strstr(file_path, " - ");
			if (song.sep_pos)
			{ // ???§Ø???????
				*song.sep_pos = '\0';
				song.artist = &file_path[9]; // ????¡¤??
				song.title = song.sep_pos + 3;
			}
			else
			{
				song.artist = "NULL";
				song.title = file_path;
				song.sep_pos = NULL; // ??§Ù????
			}
			break;

		case 1:
			// ???????? - ????
			song.sep_pos = strstr(file_path, " - ");
			if (song.sep_pos)
			{
				*song.sep_pos = '\0';
				song.title = &file_path[9];
				song.artist = song.sep_pos + 3;
			}
			else
			{
				song.artist = "NULL";
				song.title = file_path;
				song.sep_pos = NULL;
			}
			break;

		default:
			song.title = &file_path[9];
			song.artist = "NULL";
			song.sep_pos = NULL;
			break;
		}

		//  ????
		LCD_printf(5, y_base, BLACK, List_BackGround_Color, 0, "%d", i);
		// ????
		LCD_printf(30, y_base - 8, BLACK, List_BackGround_Color, 1, "%s", song.title);
		// ????
		LCD_printf(30, y_base + 8, BLACK, List_BackGround_Color, 1, "%s", song.artist);
		// ???
		LCD_printf(200, y_base + 8, BLACK, List_BackGround_Color, 1, "%d:%d", (uint16_t)song.duration / 60, (uint16_t)song.duration % 60);
	}
}
void GUI_Init(void)
{
	FF_search_files(MUSIC_PATH, ".wav", &song_count);
	FF_search_files(MUSIC_PATH, ".mp3", &song_count);
	song_page_max = (song_count + MAX_SONGS_PER_PAGE - 1) / MAX_SONGS_PER_PAGE;

	FF_search_files(PICTURE_PATH, ".jpg", &photo_count);
	FF_search_files(PICTURE_PATH, ".bmp", &photo_count);
	photo_page_max = (photo_count + MAX_PHOTOS_PER_PAGE - 1) / MAX_PHOTOS_PER_PAGE;
}

void Music_List_UI()
{
	LCD_Clear(WHITE);
	draw_header("Music List");
	draw_list_background();
	draw_back_button();
	draw_coding_select_button();
	// Page navigation
	if (currnet_song_page > 1)
	{
		LCD_Fill(15, 275, 55, 300, 0xa779);
		LCD_printf(32, 280, RED, List_BackGround_Color, 1, "%c", '<');
	}

	if (song_count > MAX_SONGS_PER_PAGE)
	{
		LCD_Fill(185, 275, 225, 300, 0xa779);
		LCD_printf(202, 280, RED, List_BackGround_Color, 1, "%c", '>');
	}

	uint8_t start_idx = (currnet_song_page - 1) * MAX_SONGS_PER_PAGE;
	draw_song_list(start_idx, MAX_SONGS_PER_PAGE);
}

void Music_Play_UI(uint8_t song_index)
{
	LCD_Clear(WHITE);
	draw_header("MP3333");
	draw_back_button();
	draw_list_background();

	// Song title
	FF_get_file_by_index(MUSIC_PATH, ".wav", index, current_song.path);
	LCD_printf_center(50, BLUE, List_BackGround_Color, 1, current_song.path);

	// Play/Pause button
	POINT_COLOR = WHITE;
	Fill_Triangle(100, 130, 100, 180, 143, 155);

	// Progress bar
	LCD_FillRoundRectangle(20, 230, 220, 250, 10);
	gui_circle(30, 240, BLUE, 10, 1);
}

void Photo_List_UI()
{
	LCD_Clear(WHITE);
	draw_header("???§Ò?");
	draw_list_background();
	draw_back_button();

	// ?????????
	if (currnet_photo_page > 1)
	{
		LCD_Fill(15, 275, 55, 300, List_BackGround_Color);
		LCD_printf(32, 280, RED, List_BackGround_Color, 1, "%c", '<');
	}
	if (currnet_photo_page < photo_page_max)
	{
		LCD_Fill(185, 275, 225, 300, List_BackGround_Color);
		LCD_printf(202, 280, RED, List_BackGround_Color, 1, "%c", '>');
	}

	uint8_t start_idx = (currnet_photo_page - 1) * MAX_PHOTOS_PER_PAGE;
	draw_photo_list(start_idx);
}

void Photo_Disp_UI(uint8_t photo_index)
{
	char file_path[256];
	char *file_ext;
	LCD_Clear(WHITE);
	draw_back_button();

	FF_get_file_by_index(PICTURE_PATH, ".jpg", photo_index, file_path);
	if (FF_get_file_by_index(PICTURE_PATH, ".jpg", photo_index, file_path) != FR_OK)
	{
		FF_get_file_by_index(PICTURE_PATH, ".bmp", photo_index, file_path);
	}
	file_ext = FF_get_file_ext_name(file_path);
	if (file_ext != NULL && strcasecmp(file_ext, "jpg") == 0)
	{
		IMG_Show_JPEG(file_path, 0, 120, 160);
	}
	else if (file_ext != NULL && strcasecmp(file_ext, "bmp") == 0)
	{
		IMG_Show_BMP(file_path, 120, 160);
	}
}

void Music_Record_UI()
{
	LCD_Clear(WHITE);
	draw_header("????§Ò?");
	draw_list_background();
	draw_back_button();

	// Control buttons
	POINT_COLOR = BLUE;
	LCD_Fill(40, 260, 100, 285, List_BackGround_Color);	 // Start
	LCD_Fill(140, 260, 200, 285, List_BackGround_Color); // Stop

	POINT_COLOR = RED;
	// LCD_ShowString(50, 265, 16, (uint8_t *)"Start", 1);
	// LCD_ShowString(150, 265, 16, (uint8_t *)"Stop", 1);

	// Play recent record button
	POINT_COLOR = BRED;
	LCD_Fill(70, 150, 170, 195, List_BackGround_Color);
	POINT_COLOR = RED;
	// LCD_ShowString(80, 155, 16, (uint8_t *)"Play Recent", 1);
	// LCD_ShowString(95, 172, 16, (uint8_t *)"Record", 1);
}

void Recorder_List_UI()
{
	LCD_Clear(WHITE);
	draw_header("???????");
	draw_list_background();
	draw_back_button();

	// LCD_ShowString(0, 60, 16, (uint8_t *)"Recent Record is 1.WAV,playing", 1);
	//	WAV_Play("0:/RECORDER/1.WAV");
}

// Optimized touch handling
static void handle_main_touch()
{
	for (int i = 0; i < 4; i++)
	{
		if (is_touch_in_area(&main_icons[i]))
		{
			switch (i)
			{
			case 0:
				displaymode = Music_List;
				break;
			case 1:
				displaymode = Photo_List;
				break;
			case 2:
				displaymode = Recorder;
				break;
			case 3: /* Book functionality */
				break;
			}
			break;
		}
	}
}

static void handle_music_list_touch()
{
	if (is_back_button_pressed())
	{
		displaymode = Mainpage;
		return;
	}
	
	static uint32_t last_press_time = 0;
	if (is_coding_select_button_pressed()&&(HAL_GetTick() - last_press_time) > 500)
	{
		last_press_time = HAL_GetTick();
		if (coding_select)
		{
			if (!WAV_SetDecMode(WAV_DEC_SW)&&!MP3_Set_Out_Mode(MP3_DAC_Out))
			{
				coding_select = 0;
				printf("Decode mode set to software\r\n");
			}
		}
		else
		{
			if (!WAV_SetDecMode(WAV_DEC_HW)&&!MP3_Set_Out_Mode(MP3_I2S_Out))
			{
				coding_select = 1;
				printf("Decode mode set to hardware\r\n");
			}
		}
		draw_coding_select_button();
	}

	// List item selection
	uint8_t item_idx = get_list_item_index(tp_dev.y[0]);
	if (item_idx < MAX_SONGS_PER_PAGE)
	{
		index = (currnet_song_page - 1) * MAX_SONGS_PER_PAGE + item_idx;
		if (index < song_count)
		{
			char file_path[256] = {};

			if (FF_get_file_by_index(MUSIC_PATH, ".wav", index, file_path))
			{
				FF_get_file_by_index(MUSIC_PATH, ".mp3", index, file_path);
			}
			strcpy(current_song.path, file_path);

			displaymode = Music_Play;
			is_play = false;
			x_pos1 = 30;
		}
		return;
	}

	// Page navigation
	GUI_TouchArea_t prev_page = {15, 275, 40, 25};
	GUI_TouchArea_t next_page = {185, 275, 40, 25};

	if (is_touch_in_area(&prev_page) && currnet_song_page > 1)
	{
		currnet_song_page--;
	}
	else if (is_touch_in_area(&next_page) && currnet_song_page < song_page_max)
	{
		currnet_song_page++;
	}
}

static void handle_music_play_touch()
{
	if (is_back_button_pressed())
	{
		displaymode = Music_List;
		return;
	}

	// Play/Pause button
	GUI_TouchArea_t play_btn = {90, 130, 63, 50};
	if (is_touch_in_area(&play_btn))
	{
		FL_DelayMs(100); // Debounce
		is_play = !is_play;
		if (is_play)
		{
			char *file_ext_p;
			file_ext_p = FF_get_file_ext_name(current_song.path);
			if (strcasecmp(file_ext_p, "mp3") == 0)
			{
				static FIL mp3_file;
				FRESULT res;
				res = f_open(&mp3_file, current_song.path, FA_READ);
				if (res != FR_OK)
				{
					printf("f_open failed %d \\r\n", res);
				}
				MP3_Play_Start(&mp3_file);
			}
			else if (strcasecmp(file_ext_p, "wav") == 0)
			{
				WAV_Play(current_song.path);
			}
		}
		else
		{
			//			WAV_STOP();
		}
		return;
	}

	// Progress bar
	GUI_TouchArea_t progress_bar = {30, 230, 180, 20};
	if (is_touch_in_area(&progress_bar))
	{
		x_pos = tp_dev.x[0];
		x_pos1 = x_pos;
	}
}

static void handle_photo_list_touch()
{
	if (is_back_button_pressed())
	{
		displaymode = Mainpage;
		return;
	}

	uint8_t item_idx = get_list_item_index(tp_dev.y[0]);
	if (item_idx < MAX_PHOTOS_PER_PAGE && item_idx != 0xFF)
	{
		index = (currnet_photo_page - 1) * MAX_PHOTOS_PER_PAGE + item_idx;
		if (index < photo_count)
			displaymode = Photo_Disp;
	}

	// ??????????
	GUI_TouchArea_t prev_page = {15, 275, 40, 25};
	GUI_TouchArea_t next_page = {185, 275, 40, 25};

	if (is_touch_in_area(&prev_page) && currnet_photo_page > 1)
	{
		currnet_photo_page--;
		Photo_List_UI(); // ??????????
	}
	else if (is_touch_in_area(&next_page) && currnet_photo_page < photo_page_max)
	{
		currnet_photo_page++;
		Photo_List_UI(); // ??????????
	}
}

static void handle_recording_touch()
{
	if (is_back_button_pressed())
	{
		displaymode = Mainpage;
		return;
	}

	// Play recent record
	GUI_TouchArea_t play_recent = {70, 150, 100, 45};
	if (is_touch_in_area(&play_recent))
	{
		displaymode = Recorder_List;
		return;
	}

	// Start/Stop buttons
	GUI_TouchArea_t start_btn = {40, 260, 60, 25};
	GUI_TouchArea_t stop_btn = {140, 260, 60, 25};

	if (is_touch_in_area(&start_btn))
	{
		is_recording = true;
	}
	else if (is_touch_in_area(&stop_btn))
	{
		is_recording = false;
	}
}

void Scan_Handler()
{
	if (!(tp_dev.sta & (1 << 7)))
		return; // No touch detected

	WAV_Play_Pause();
	MP3_Play_Pause();

	switch (displaymode)
	{
	case Mainpage:
		handle_main_touch();
		break;
	case Music_List:
		handle_music_list_touch();
		break;
	case Music_Play:
		handle_music_play_touch();
		break;
	case Photo_List:
		handle_photo_list_touch();
		break;
	case Photo_Disp:
		if (is_back_button_pressed())
			displaymode = Photo_List;
		break;
	case Recorder:
		handle_recording_touch();
		break;
	case Recorder_List:
		if (is_back_button_pressed())
			displaymode = Recorder;
		break;
	}

	WAV_Play_Resume();
	MP3_Play_Resume();
}

bool Event_CallBack(uint8_t mode, uint8_t page, uint8_t current_index, bool play, uint8_t progress_x)
{

	static struct
	{
		bool init_flag;
		bool play_flag;
		bool move_flag;
		uint8_t last_mode;
		uint8_t last_page;
		bool last_play;
		uint8_t last_pos;
		bool return_value;
	} state = {0};

	// Check for state changes
	if (state.last_mode != mode || state.last_page != page)
	{
		state.init_flag = true;
		state.last_mode = mode;
		state.last_page = page;
	}

	if (state.last_play != play)
	{
		state.play_flag = true;
		state.last_play = play;
	}

	if (state.last_pos != progress_x)
	{
		state.move_flag = true;
		state.play_flag = true;
		play = false; // Stop when moving
		state.last_pos = progress_x;
	}

	// Handle play/pause UI updates
	if (state.play_flag && mode == Music_Play)
	{

		LCD_Fill(90, 100, 153, 180, List_BackGround_Color);

		if (play)
		{
			// Show pause icon (two bars)
			LCD_Fill(90, 130, 110, 180, BRED);
			LCD_Fill(133, 130, 153, 180, BRED);
			state.return_value = true;
		}
		else
		{
			// Show play icon (triangle)
			Fill_Triangle(100, 130, 100, 180, 143, 155);
			state.return_value = false;
		}
		state.play_flag = false;
	}

	// Handle progress bar updates
	if (state.move_flag && mode == Music_Play)
	{
		LCD_FillRoundRectangle(20, 230, 220, 250, 10);
		gui_circle(progress_x, 240, BLUE, 10, 1);
		state.move_flag = false;
	}

	// Handle UI initialization
	if (state.init_flag)
	{
		WAV_Play_Pause();
		MP3_Play_Pause();
		switch (mode)
		{
		case Mainpage:
			Music_Player_UI();
			break;
		case Music_List:
			Music_List_UI();
			break;
		case Music_Play:
			Music_Play_UI(current_index);
			break;
		case Photo_List:
			Photo_List_UI();
			break;
		case Photo_Disp:
			Photo_Disp_UI(current_index);
			break;
		case Recorder:
			Music_Record_UI();
			break;
		case Recorder_List:
			Recorder_List_UI();
			break;
		}
		state.init_flag = false;
		WAV_Play_Resume();
		MP3_Play_Resume();
	}

	return state.return_value;
}