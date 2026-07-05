#pragma once

#define COLOR_BG     RGB(20, 20, 20)      // 棋盘背景
#define COLOR_SNAKE_HEAD  RGB(255, 50, 50) // 蛇头
#define COLOR_SNAKE_BODY  RGB(0, 200, 0)   // 蛇身
#define COLOR_SNAKE2_HEAD RGB(0, 162, 255) // 2P蛇头
#define COLOR_SNAKE2_BODY RGB(0, 210, 210) // 2P蛇身
#define COLOR_FOOD   RGB(255, 255, 0)      // 食物
#define COLOR_ANGEL_FOOD RGB(255, 170, 220) // 天使果
#define COLOR_WALL   RGB(128, 128, 128)    // 墙壁
#include"rule.h"
#include <graphics.h>


const int MAP_SIZE = 40;   // 地图行/列数
const int CELL = 16;       // 每个格子的像素边长 (640/40)
const int WINDOW_WIDTH = 1048;
const int WINDOW_HEIGHT = 640;
const int BOARD_SIZE = 640;

class menu
{
public:
	menu();
	~menu();
	void show_menu(wall& wall);
	void show_main_menu();
	void show_single_menu();
	void show_version_map_menu(const wchar_t* title);
	void show_double_menu();
	void show_online_menu();
	void show_double_map_menu(const wchar_t* title);
	void show_rule_menu();
	void show_single_game(wall& wall, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest, int score, int snakeLength, int foodCount, int wallLeft, bool gameOver);
	void show_double_game(wall& wall, const wchar_t* version, const wchar_t* mapName, int player1Score, int player1Length, int player1Lives, int player2Score, int player2Length, int player2Lives, int foodCount, const wchar_t* resultText);
private:
	void draw_background();
	void draw_button(int x, int y, int width, int height, const wchar_t* text, COLORREF fillColor);
	void draw_title(int x, int y, int width, int height, const wchar_t* text);
	void draw_map(wall& wall, int x, int y, int width, int height);
	void draw_map_preview(int mapId, int x, int y, int width, int height);
	void draw_info_text(int x, int y, const wchar_t* label, const wchar_t* value);
};
