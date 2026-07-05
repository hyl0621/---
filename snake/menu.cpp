#include"menu.h"
#include <algorithm>
#include <cmath>
#include <cwchar>
#include <graphics.h>
#include <string>
#include <windows.h>

namespace
{
	const COLORREF COLOR_PAGE_BG = RGB(246, 232, 179);
	const COLORREF COLOR_PANEL_BG = RGB(246, 232, 179);
	const COLORREF COLOR_GRID = RGB(40, 40, 40);
	const COLORREF COLOR_TEXT = RGB(55, 42, 25);
	const COLORREF COLOR_BUTTON_TEXT = RGB(255, 255, 255);
	const COLORREF COLOR_TITLE = RGB(255, 0, 0);
	const COLORREF COLOR_BUTTON = RGB(68, 114, 196);
	const COLORREF COLOR_BACK = RGB(112, 173, 71);
	const COLORREF COLOR_RESTART = RGB(255, 192, 0);

	int scale_x(double pptX)
	{
		return static_cast<int>(pptX * WINDOW_WIDTH / 1280.0 + 0.5);
	}

	int scale_y(double pptY)
	{
		return static_cast<int>(pptY * WINDOW_HEIGHT / 720.0 + 0.5);
	}

	void write_number(wchar_t* buffer, int size, int value)
	{
		swprintf_s(buffer, size, L"%d", value);
	}

	enum class HeadDirection
	{
		Up = 0,
		Right = 1,
		Down = 2,
		Left = 3
	};

	struct ImageAssets
	{
		bool loaded = false;
		bool player1Loaded = false;
		bool player2Loaded = false;
		bool normalFoodLoaded = false;
		bool angelFoodLoaded = false;
		int width = 0;
		int height = 0;
		IMAGE player1[4];
		IMAGE player2[4];
		IMAGE normalFood;
		IMAGE angelFood;
	};

	ImageAssets g_assets;

	bool file_exists(const wchar_t* path)
	{
		DWORD attributes = GetFileAttributesW(path);
		return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
	}

	std::wstring resolve_asset_path(const wchar_t* fileName)
	{
		const wchar_t* prefixes[] = {
			L"",
			L"snake\\",
			L"snake\\snake\\",
			L"..\\..\\snake\\",
			L"..\\..\\snake\\snake\\"
		};

		for (const wchar_t* prefix : prefixes)
		{
			std::wstring path = prefix;
			path += fileName;
			if (file_exists(path.c_str()))
			{
				return path;
			}
		}

		return L"";
	}

	bool load_resized_image(IMAGE& image, const wchar_t* fileName, int width, int height)
	{
		const std::wstring path = resolve_asset_path(fileName);
		if (path.empty())
		{
			return false;
		}

		loadimage(&image, path.c_str(), width, height, true);
		return true;
	}

	void rotate_head_images(IMAGE* heads, IMAGE& source)
	{
		const double pi = 3.14159265358979323846;
		rotateimage(&heads[static_cast<int>(HeadDirection::Down)], &source, 0, COLOR_BG, false, true);
		rotateimage(&heads[static_cast<int>(HeadDirection::Up)], &source, pi, COLOR_BG, false, true);
		rotateimage(&heads[static_cast<int>(HeadDirection::Left)], &source, pi / 2, COLOR_BG, false, true);
		rotateimage(&heads[static_cast<int>(HeadDirection::Right)], &source, -pi / 2, COLOR_BG, false, true);
	}

	void ensure_assets_loaded(int width, int height)
	{
		if (width < 1 || height < 1)
		{
			return;
		}

		if (g_assets.loaded && g_assets.width == width && g_assets.height == height)
		{
			return;
		}

		g_assets = ImageAssets();
		g_assets.loaded = true;
		g_assets.width = width;
		g_assets.height = height;

		IMAGE player1Source;
		IMAGE player2Source;
		if (load_resized_image(player1Source, L"player1.png", width, height))
		{
			rotate_head_images(g_assets.player1, player1Source);
			g_assets.player1Loaded = true;
		}
		if (load_resized_image(player2Source, L"player2.png", width, height))
		{
			rotate_head_images(g_assets.player2, player2Source);
			g_assets.player2Loaded = true;
		}

		g_assets.normalFoodLoaded = load_resized_image(g_assets.normalFood, L"normal food.png", width, height);
		g_assets.angelFoodLoaded = load_resized_image(g_assets.angelFood, L"angel food.png", width, height);
	}

	HeadDirection infer_head_direction(wall& wall, int row, int col, char bodySymbol)
	{
		if (row + 1 < MAP_SIZE && wall.map[row + 1][col] == bodySymbol)
		{
			return HeadDirection::Up;
		}
		if (row - 1 >= 0 && wall.map[row - 1][col] == bodySymbol)
		{
			return HeadDirection::Down;
		}
		if (col + 1 < MAP_SIZE && wall.map[row][col + 1] == bodySymbol)
		{
			return HeadDirection::Left;
		}
		if (col - 1 >= 0 && wall.map[row][col - 1] == bodySymbol)
		{
			return HeadDirection::Right;
		}
		return HeadDirection::Down;
	}

	void draw_asset_cell(int left, int top, int right, int bottom, IMAGE* image)
	{
		setfillcolor(COLOR_BG);
		solidrectangle(left, top, right, bottom);
		if (image != nullptr)
		{
			putimage(left, top, image);
		}
	}
}

menu::menu()
{
}

menu::~menu()
{
}

void menu::draw_background()
{
	setbkcolor(COLOR_PAGE_BG);
	cleardevice();
	setbkmode(TRANSPARENT);
}

void menu::draw_button(int x, int y, int width, int height, const wchar_t* text, COLORREF fillColor)
{
	setfillcolor(fillColor);
	setlinecolor(RGB(210, 210, 210));
	solidroundrect(x, y, x + width, y + height, 8, 8);
	roundrect(x, y, x + width, y + height, 8, 8);

	RECT rect = { x, y, x + width, y + height };
	settextcolor(COLOR_BUTTON_TEXT);
	settextstyle(28, 0, L"Microsoft YaHei");
	drawtext(text, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void menu::draw_title(int x, int y, int width, int height, const wchar_t* text)
{
	RECT rect = { x, y, x + width, y + height };
	settextcolor(COLOR_TITLE);
	settextstyle(46, 0, L"Microsoft YaHei");
	drawtext(text, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void menu::draw_map(wall& wall, int x, int y, int width, int height)
{
	ensure_assets_loaded((std::max)(1, width / MAP_SIZE), (std::max)(1, height / MAP_SIZE));

	for (int i = 0; i < MAP_SIZE; ++i)
	{
		for (int j = 0; j < MAP_SIZE; ++j)
		{
			const int left = x + j * width / MAP_SIZE;
			const int top = y + i * height / MAP_SIZE;
			const int right = x + (j + 1) * width / MAP_SIZE - 1;
			const int bottom = y + (i + 1) * height / MAP_SIZE - 1;

			COLORREF color = COLOR_BG;
			IMAGE* image = nullptr;
			switch (wall.map[i][j])
			{
			case ' ':
				color = COLOR_BG;
				break;
			case '@':
				color = COLOR_SNAKE_HEAD;
				if (g_assets.player1Loaded)
				{
					image = &g_assets.player1[static_cast<int>(infer_head_direction(wall, i, j, '*'))];
				}
				break;
			case '*':
				color = COLOR_SNAKE_BODY;
				break;
			case '&':
				color = COLOR_SNAKE2_HEAD;
				if (g_assets.player2Loaded)
				{
					image = &g_assets.player2[static_cast<int>(infer_head_direction(wall, i, j, '+'))];
				}
				break;
			case '+':
				color = COLOR_SNAKE2_BODY;
				break;
			case '$':
				color = COLOR_FOOD;
				if (g_assets.normalFoodLoaded)
				{
					image = &g_assets.normalFood;
				}
				break;
			case ANGEL_FOOD:
				color = COLOR_ANGEL_FOOD;
				if (g_assets.angelFoodLoaded)
				{
					image = &g_assets.angelFood;
				}
				break;
			case '#':
				color = COLOR_WALL;
				break;
			}

			if (image != nullptr)
			{
				draw_asset_cell(left, top, right, bottom, image);
			}
			else
			{
				setfillcolor(color);
				solidrectangle(left, top, right, bottom);
			}
			setlinecolor(COLOR_GRID);
			rectangle(left, top, right, bottom);
		}
	}
}

void menu::draw_map_preview(int mapId, int x, int y, int width, int height)
{
	::wall preview(mapId);
	draw_map(preview, x, y, width, height);
}

void menu::draw_info_text(int x, int y, const wchar_t* label, const wchar_t* value)
{
	settextcolor(COLOR_TEXT);
	settextstyle(24, 0, L"Microsoft YaHei");
	outtextxy(x, y, label);

	if (value != nullptr && value[0] != L'\0')
	{
		outtextxy(x + textwidth(label) + 10, y, value);
	}
}

void menu::show_main_menu()
{
	draw_background();
	draw_title(scale_x(488), scale_y(36), scale_x(304), scale_y(116), L"\u8d2a\u5403\u86c7");
	draw_button(scale_x(450), scale_y(185), scale_x(380), scale_y(78), L"\u5355\u4eba\u6a21\u5f0f", COLOR_BUTTON);
	draw_button(scale_x(450), scale_y(312), scale_x(380), scale_y(78), L"\u7ebf\u4e0b\u53cc\u4eba\u6a21\u5f0f", RGB(112, 173, 71));
	draw_button(scale_x(450), scale_y(440), scale_x(380), scale_y(78), L"\u7ebf\u4e0a\u53cc\u4eba\u6a21\u5f0f", RGB(237, 125, 49));
	draw_button(scale_x(450), scale_y(568), scale_x(380), scale_y(78), L"\u89c4\u5219\u4ecb\u7ecd", RGB(165, 165, 165));
}

void menu::show_rule_menu()
{
	draw_background();
	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);

	settextcolor(COLOR_TITLE);
	settextstyle(44, 0, L"Microsoft YaHei");
	RECT title = { scale_x(48), scale_y(32), scale_x(850), scale_y(105) };
	drawtext(L"\u8d2a\u5403\u86c7\u89c4\u5219\u4ecb\u7ecd\uff1a", &title, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

	const wchar_t* ruleText =
		L"\u5355\u4eba\u6a21\u5f0f\uff1a\n\u57fa\u7840\u7248\uff1a\u63a7\u5236W,S,A,D\u952e\u6765\u63a7\u5236\u5c0f\u86c7\u7684\u524d\u8fdb\u65b9\u5411\uff0c\u4ee5\u4f7f\u86c7\u5403\u6389\u9762\u677f\u4e0a\u968f\u673a\u4f4d\u7f6e\u4e0a\u7684\u98df\u7269\uff08\u4f4d\u7f6e\u968f\u673a\uff0c\u6570\u91cf\u4e3a 1-5 \u968f\u673a\uff09\u3002\u6bcf\u6b21\u6210\u529f\u5403\u6389\u98df\u7269\u540e\u5c0f\u86c7\u4f53\u957f\u5c06\u589e\u52a0\u4e00\u70b9\uff0c\u5f97\u5206\u589e\u52a0\uff1a\u666e\u901a\u679c +10 \u5206\uff0c\u5929\u4f7f\u679c +20 \u5206\u3002\u98df\u7269\u5403\u5149\u5219\u518d\u6b21\u968f\u673a\u4ea7\u751f\u3002\u5f53\u5c0f\u86c7\u649e\u5230\u8fb9\u754c\u6216\u8005\u86c7\u5934\u4e0e\u86c7\u8eab\u76f8\u649e\u65f6\uff0c\u86c7\u5c06\u6302\u6389\uff0c\u6e38\u620f\u7ed3\u675f\u3002\n"
		L"\u8fdb\u9636\u7248\uff1a\u86c7\u6302\u6389\u540e\uff0c\u6b64\u65f6\u86c7\u5c38\u8eab\u6539\u53d8\u663e\u793a\u989c\u8272\u53d8\u6210\u8fb9\u754c\uff0c\u518d\u968f\u673a\u4ea7\u751f\u65b0\u7684\u98df\u7269\u548c\u86c7\uff0c\u6e38\u620f\u7ee7\u7eed\u3002\u76f4\u5230\u5269\u4f59\u7a7a\u95f4\u4e0d\u8db3\u4ee5\u751f\u6210\u65b0\u7684\u86c7\u548c\u98df\u7269\u4e3a\u6b62\u3002\n"
		L"\u9ad8\u7ea7\u7248\uff1a\u86c7\u6302\u6389\u540e\uff0c\u6b64\u65f6\u86c7\u5c38\u8eab\u6539\u53d8\u663e\u793a\u989c\u8272\u53d8\u6210\u98df\u7269\uff0c\u518d\u968f\u673a\u4ea7\u751f\u65b0\u7684\u98df\u7269\u548c\u86c7\uff0c\u6e38\u620f\u7ee7\u7eed\u3002\u76f4\u5230\u649e\u5899\u6b21\u6570>5\uff0c\u6216\u5269\u4f59\u7a7a\u95f4\u4e0d\u8db3\u4ee5\u751f\u6210\u65b0\u7684\u86c7\u548c\u98df\u7269\u4e3a\u6b62\u3002\n\n"
		L"\u7ebf\u4e0b\u53cc\u4eba\u6a21\u5f0f\uff1a\n\u4e00\u547d\u901f\u901a\uff1a\u6bcf\u4e2a\u4eba\u53ea\u6709\u4e00\u6761\u547d\u3002\n\u591a\u547d\u901f\u901a\uff1a\u6bcf\u4e2a\u4eba\u6709\u4e09\u6761\u547d\u3002\n\n"
		L"\u7ebf\u4e0a\u53cc\u4eba\u6a21\u5f0f\uff1a\u548c\u7ebf\u4e0b\u6a21\u5f0f\u76f8\u540c\uff0c\u4f46\u662f\u6ce8\u610f\u8f93\u5165\u6b63\u786e\u7684\u623f\u95f4\u53f7\u3002";

	settextcolor(COLOR_TEXT);
	settextstyle(23, 0, L"Microsoft YaHei");
	RECT body = { scale_x(48), scale_y(118), WINDOW_WIDTH - scale_x(38), WINDOW_HEIGHT - scale_y(16) };
	drawtext(ruleText, &body, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_EDITCONTROL);
}

void menu::show_single_menu()
{
	draw_background();
	draw_title(scale_x(68), scale_y(41), scale_x(222), scale_y(68), L"\u5355\u4eba\u6a21\u5f0f");
	draw_button(scale_x(362), scale_y(157), scale_x(437), scale_y(115), L"\u57fa\u7840\u7248", COLOR_BUTTON);
	draw_button(scale_x(362), scale_y(355), scale_x(437), scale_y(115), L"\u8fdb\u9636\u7248", COLOR_BUTTON);
	draw_button(scale_x(362), scale_y(525), scale_x(437), scale_y(115), L"\u9ad8\u7ea7\u7248", COLOR_BUTTON);
	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);
}

void menu::show_version_map_menu(const wchar_t* title)
{
	draw_background();
	draw_title(scale_x(51), scale_y(40), scale_x(173), scale_y(68), title);
	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);

	draw_map_preview(1, scale_x(90), scale_y(176), scale_x(267), scale_y(269));
	draw_map_preview(2, scale_x(513), scale_y(176), scale_x(268), scale_y(269));
	draw_map_preview(3, scale_x(914), scale_y(176), scale_x(267), scale_y(269));

	draw_button(scale_x(119), scale_y(507), scale_x(210), scale_y(58), L"\u865a\u65e0", COLOR_BUTTON);
	draw_button(scale_x(542), scale_y(507), scale_x(210), scale_y(58), L"\u56f4\u5899", COLOR_BUTTON);
	draw_button(scale_x(943), scale_y(507), scale_x(210), scale_y(58), L"\u5341\u5b57\u4e4b\u57ce", COLOR_BUTTON);
}

void menu::show_double_menu()
{
	draw_background();
	draw_title(scale_x(62), scale_y(34), scale_x(318), scale_y(68), L"\u7ebf\u4e0b\u53cc\u4eba\u6a21\u5f0f");
	draw_button(scale_x(185), scale_y(306), scale_x(306), scale_y(129), L"\u4e00\u547d\u901f\u901a", COLOR_BUTTON);
	draw_button(scale_x(772), scale_y(306), scale_x(306), scale_y(129), L"\u591a\u547d\u901f\u901a", COLOR_BUTTON);
	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);
}

void menu::show_online_menu()
{
	draw_background();
	draw_title(scale_x(62), scale_y(34), scale_x(318), scale_y(68), L"\u7ebf\u4e0a\u53cc\u4eba\u6a21\u5f0f");
	draw_button(scale_x(185), scale_y(210), scale_x(306), scale_y(100), L"\u521b\u5efa\u4e00\u547d\u623f\u95f4", COLOR_BUTTON);
	draw_button(scale_x(772), scale_y(210), scale_x(306), scale_y(100), L"\u521b\u5efa\u591a\u547d\u623f\u95f4", COLOR_BUTTON);
	draw_button(scale_x(478), scale_y(398), scale_x(306), scale_y(100), L"\u52a0\u5165\u623f\u95f4", RGB(237, 125, 49));
	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);
}

void menu::show_double_map_menu(const wchar_t* title)
{
	draw_background();

	settextcolor(COLOR_TITLE);
	settextstyle(42, 0, L"Microsoft YaHei");
	outtextxy(scale_x(62), scale_y(54), title);

	draw_button(scale_x(1045), scale_y(25), scale_x(204), scale_y(83), L"\u8fd4\u56de", COLOR_BACK);

	draw_map_preview(1, scale_x(90), scale_y(176), scale_x(267), scale_y(269));
	draw_map_preview(2, scale_x(513), scale_y(176), scale_x(268), scale_y(269));
	draw_map_preview(3, scale_x(914), scale_y(176), scale_x(267), scale_y(269));

	draw_button(scale_x(119), scale_y(507), scale_x(210), scale_y(58), L"\u865a\u65e0", COLOR_BUTTON);
	draw_button(scale_x(542), scale_y(507), scale_x(210), scale_y(58), L"\u56f4\u5899", COLOR_BUTTON);
	draw_button(scale_x(943), scale_y(507), scale_x(210), scale_y(58), L"\u5341\u5b57\u4e4b\u57ce", COLOR_BUTTON);

	settextcolor(COLOR_TEXT);
	settextstyle(20, 0, L"Microsoft YaHei");
	RECT left = { scale_x(105), scale_y(592), scale_x(350), scale_y(635) };
	RECT middle = { scale_x(555), scale_y(592), scale_x(760), scale_y(635) };
	RECT right = { scale_x(955), scale_y(592), scale_x(1160), scale_y(635) };
	drawtext(L"\u6781\u81f4\u7684\u6218\u6597\uff0c\u5feb\u5feb\u591a\u5403\u98df\u7269\u5427\uff01", &left, DT_CENTER | DT_WORDBREAK);
	drawtext(L"\u5408\u7406\u5229\u7528\u5730\u5f62\u6218\u80dc\u5bf9\u65b9", &middle, DT_CENTER | DT_WORDBREAK);
	drawtext(L"\u5408\u7406\u5229\u7528\u5730\u5f62\u6218\u80dc\u5bf9\u65b9", &right, DT_CENTER | DT_WORDBREAK);
}

void menu::show_menu(wall& wall)
{
	show_single_game(wall, L"", L"", L"", 0, 0, 0, 0, -1, false);
}

void menu::show_single_game(wall& wall, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest, int score, int snakeLength, int foodCount, int wallLeft, bool gameOver)
{
	draw_background();
	draw_map(wall, 0, 0, BOARD_SIZE, BOARD_SIZE);

	setfillcolor(COLOR_PANEL_BG);
	solidrectangle(BOARD_SIZE, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
	setlinecolor(RGB(70, 70, 70));
	line(BOARD_SIZE, 0, BOARD_SIZE, WINDOW_HEIGHT);

	wchar_t scoreText[32];
	wchar_t historyText[32];
	wchar_t lengthText[32];
	wchar_t foodText[32];
	wchar_t wallText[32];
	write_number(historyText, 32, historyBest);
	write_number(scoreText, 32, score);
	write_number(lengthText, 32, snakeLength);
	write_number(foodText, 32, foodCount);
	write_number(wallText, 32, wallLeft);

	draw_info_text(652, 45, L"\u7248\u672c\uff1a", version);
	draw_info_text(652, 85, L"\u5730\u56fe\uff1a", mapName);
	draw_info_text(652, 135, L"\u7528\u6237\u540d\uff1a", userName);
	draw_info_text(652, 190, L"\u5386\u53f2\u6700\u9ad8\uff1a", historyText);
	draw_info_text(652, 245, L"\u5206\u6570\uff1a", scoreText);
	draw_info_text(652, 300, L"\u86c7\u8eab\u957f\u5ea6\uff1a", lengthText);
	if (wallLeft >= 0)
	{
		draw_info_text(652, 355, L"\u5269\u4f59\u649e\u5899\u6b21\u6570\uff1a", wallText);
	}
	draw_info_text(652, 420, L"\u573a\u4e0a\u5269\u4f59\u98df\u7269\u6570\u91cf\uff1a", foodText);

	if (gameOver)
	{
		settextcolor(COLOR_TITLE);
		settextstyle(32, 0, L"Microsoft YaHei");
		RECT over = { 680, 485, WINDOW_WIDTH - 20, 570 };
		drawtext(L"\u4f60\u5df2\u6b7b\u4ea1\uff01", &over, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	draw_button(674, 562, 160, 54, L"\u91cd\u65b0\u5f00\u59cb", COLOR_RESTART);
	draw_button(880, 562, 140, 54, L"\u8fd4\u56de", COLOR_BACK);
}

void menu::show_double_game(wall& wall, const wchar_t* version, const wchar_t* mapName, int player1Score, int player1Length, int player1Lives, int player2Score, int player2Length, int player2Lives, int foodCount, const wchar_t* resultText)
{
	draw_background();
	draw_map(wall, 0, 0, BOARD_SIZE, BOARD_SIZE);

	setfillcolor(COLOR_PANEL_BG);
	solidrectangle(BOARD_SIZE, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
	setlinecolor(RGB(70, 70, 70));
	line(BOARD_SIZE, 0, BOARD_SIZE, WINDOW_HEIGHT);

	wchar_t p1ScoreText[32];
	wchar_t p1LengthText[32];
	wchar_t p1LivesText[32];
	wchar_t p2ScoreText[32];
	wchar_t p2LengthText[32];
	wchar_t p2LivesText[32];
	wchar_t foodText[32];
	write_number(p1ScoreText, 32, player1Score);
	write_number(p1LengthText, 32, player1Length);
	write_number(p1LivesText, 32, player1Lives);
	write_number(p2ScoreText, 32, player2Score);
	write_number(p2LengthText, 32, player2Length);
	write_number(p2LivesText, 32, player2Lives);
	write_number(foodText, 32, foodCount);

	draw_info_text(652, 45, L"\u7248\u672c\uff1a", version);
	draw_info_text(652, 85, L"\u5730\u56fe\uff1a", mapName);
	draw_info_text(650, 135, L"player1:", L"");
	draw_info_text(835, 135, L"player2:", L"");
	draw_info_text(650, 200, L"\u5206\u6570\uff1a", p1ScoreText);
	draw_info_text(835, 200, L"\u5206\u6570\uff1a", p2ScoreText);
	draw_info_text(650, 270, L"\u86c7\u8eab\u957f\u5ea6\uff1a", p1LengthText);
	draw_info_text(835, 270, L"\u86c7\u8eab\u957f\u5ea6\uff1a", p2LengthText);
	draw_info_text(650, 335, L"\u5269\u4f59\u751f\u547d\uff1a", p1LivesText);
	draw_info_text(835, 335, L"\u5269\u4f59\u751f\u547d\uff1a", p2LivesText);
	draw_info_text(650, 420, L"\u573a\u4e0a\u5269\u4f59\u98df\u7269\u6570\u91cf\uff1a", foodText);

	if (resultText != nullptr && resultText[0] != L'\0')
	{
		settextcolor(COLOR_TITLE);
		settextstyle(26, 0, L"Microsoft YaHei");
		RECT result = { 665, 485, WINDOW_WIDTH - 20, 570 };
		drawtext(resultText, &result, DT_CENTER | DT_WORDBREAK);
	}

	draw_button(674, 562, 160, 54, L"\u91cd\u65b0\u5f00\u59cb", COLOR_RESTART);
	draw_button(880, 562, 140, 54, L"\u8fd4\u56de", COLOR_BACK);
}
