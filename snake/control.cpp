#include"../../Client.h"
#include"control.h"
#include <cstdlib>
#include <ctime>
#include <cwchar>

namespace
{
	const char* HISTORY_USER = "root";
	const wchar_t* HISTORY_USER_TEXT = L"root";

	bool prompt_narrow_text(const wchar_t* title, const wchar_t* prompt, const wchar_t* defaultText, char* output, int outputSize)
	{
		wchar_t buffer[128] = { 0 };
		if (defaultText != nullptr)
		{
			wcsncpy_s(buffer, defaultText, _TRUNCATE);
		}

		if (!InputBox(buffer, 128, prompt, title, defaultText))
		{
			return false;
		}

		return WideCharToMultiByte(CP_ACP, 0, buffer, -1, output, outputSize, nullptr, nullptr) > 0 && output[0] != '\0';
	}

	bool prompt_room_id(unsigned int& roomId)
	{
		char roomText[40] = { 0 };
		if (!prompt_narrow_text(L"\u52a0\u5165\u623f\u95f4", L"\u8bf7\u8f93\u5165\u623f\u95f4\u53f7", L"", roomText, 40))
		{
			return false;
		}

		char* end = nullptr;
		const unsigned long parsed = std::strtoul(roomText, &end, 10);
		if (end == roomText || *end != '\0')
		{
			return false;
		}
		roomId = static_cast<unsigned int>(parsed);
		return true;
	}

	bool prompt_network_base(char* ip, int ipSize, char* name, int nameSize)
	{
		return prompt_narrow_text(L"\u8fde\u63a5\u670d\u52a1\u5668", L"\u8bf7\u8f93\u5165\u670d\u52a1\u5668 IP", L"127.0.0.1", ip, ipSize) &&
			prompt_narrow_text(L"\u8fde\u63a5\u670d\u52a1\u5668", L"\u8bf7\u8f93\u5165\u6635\u79f0", L"root", name, nameSize);
	}
}

control::control()
	: history("history.txt")
{
	current_page = Page::Main;
	current_single_mode = SingleMode::Original;
	current_double_mode = DoubleMode::OneLife;
	running = true;
}

control::~control()
{
}

void control::run()
{
	srand(static_cast<unsigned int>(time(nullptr)));
	initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);

	draw_current_page();

	while (running)
	{
		if (peekmessage(&msg, EX_MOUSE | EX_KEY | EX_WINDOW))
		{
			if (msg.message == WM_CLOSE)
			{
				running = false;
			}
			else if (msg.message == WM_KEYDOWN)
			{
				handle_key(msg.vkcode);
			}
			else if (msg.message == WM_LBUTTONDOWN)
			{
				handle_click(msg.x, msg.y);
			}
		}

		Sleep(10);
	}

	closegraph();
}

void control::draw_current_page()
{
	switch (current_page)
	{
	case Page::Main:
		game_menu.show_main_menu();
		break;
	case Page::SingleMode:
		game_menu.show_single_menu();
		break;
	case Page::OriginalMap:
	case Page::AdvancedMap:
	case Page::SuperiorMap:
		game_menu.show_version_map_menu(current_single_title());
		break;
	case Page::DoubleMode:
		game_menu.show_double_menu();
		break;
	case Page::DoubleMap:
		game_menu.show_double_map_menu(current_double_title());
		break;
	case Page::OnlineMode:
		game_menu.show_online_menu();
		break;
	case Page::OnlineMap:
		game_menu.show_double_map_menu(current_online_title());
		break;
	case Page::Rules:
		game_menu.show_rule_menu();
		break;
	}
}

void control::handle_click(int x, int y)
{
	const Button back_button = make_button(1045, 25, 204, 83);

	switch (current_page)
	{
	case Page::Main:
		if (hit_button(make_button(450, 185, 380, 78), x, y))
		{
			current_page = Page::SingleMode;
			draw_current_page();
		}
		else if (hit_button(make_button(450, 312, 380, 78), x, y))
		{
			current_page = Page::DoubleMode;
			draw_current_page();
		}
		else if (hit_button(make_button(450, 440, 380, 78), x, y))
		{
			current_page = Page::OnlineMode;
			draw_current_page();
		}
		else if (hit_button(make_button(450, 568, 380, 78), x, y))
		{
			current_page = Page::Rules;
			draw_current_page();
		}
		break;

	case Page::Rules:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::Main;
			draw_current_page();
		}
		break;

	case Page::SingleMode:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::Main;
			draw_current_page();
		}
		else if (hit_button(make_button(362, 157, 437, 115), x, y))
		{
			current_single_mode = SingleMode::Original;
			current_page = Page::OriginalMap;
			draw_current_page();
		}
		else if (hit_button(make_button(362, 355, 437, 115), x, y))
		{
			current_single_mode = SingleMode::Advanced;
			current_page = Page::AdvancedMap;
			draw_current_page();
		}
		else if (hit_button(make_button(362, 525, 437, 115), x, y))
		{
			current_single_mode = SingleMode::Superior;
			current_page = Page::SuperiorMap;
			draw_current_page();
		}
		break;

	case Page::OriginalMap:
	case Page::AdvancedMap:
	case Page::SuperiorMap:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::SingleMode;
			draw_current_page();
		}
		else if (hit_button(make_button(119, 507, 210, 58), x, y))
		{
			start_single_game(1);
		}
		else if (hit_button(make_button(542, 507, 210, 58), x, y))
		{
			start_single_game(2);
		}
		else if (hit_button(make_button(943, 507, 210, 58), x, y))
		{
			start_single_game(3);
		}
		break;

	case Page::DoubleMode:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::Main;
			draw_current_page();
		}
		else if (hit_button(make_button(185, 306, 306, 129), x, y))
		{
			current_double_mode = DoubleMode::OneLife;
			current_page = Page::DoubleMap;
			draw_current_page();
		}
		else if (hit_button(make_button(772, 306, 306, 129), x, y))
		{
			current_double_mode = DoubleMode::MultiLife;
			current_page = Page::DoubleMap;
			draw_current_page();
		}
		break;

	case Page::DoubleMap:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::DoubleMode;
			draw_current_page();
		}
		else if (hit_button(make_button(119, 507, 210, 58), x, y))
		{
			start_double_game(1);
		}
		else if (hit_button(make_button(542, 507, 210, 58), x, y))
		{
			start_double_game(2);
		}
		else if (hit_button(make_button(943, 507, 210, 58), x, y))
		{
			start_double_game(3);
		}
		break;

	case Page::OnlineMode:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::Main;
			draw_current_page();
		}
		else if (hit_button(make_button(185, 210, 306, 100), x, y))
		{
			current_double_mode = DoubleMode::OneLife;
			current_page = Page::OnlineMap;
			draw_current_page();
		}
		else if (hit_button(make_button(772, 210, 306, 100), x, y))
		{
			current_double_mode = DoubleMode::MultiLife;
			current_page = Page::OnlineMap;
			draw_current_page();
		}
		else if (hit_button(make_button(478, 398, 306, 100), x, y))
		{
			start_online_client_game();
		}
		break;

	case Page::OnlineMap:
		if (hit_button(back_button, x, y))
		{
			current_page = Page::OnlineMode;
			draw_current_page();
		}
		else if (hit_button(make_button(119, 507, 210, 58), x, y))
		{
			start_online_host_game(1);
		}
		else if (hit_button(make_button(542, 507, 210, 58), x, y))
		{
			start_online_host_game(2);
		}
		else if (hit_button(make_button(943, 507, 210, 58), x, y))
		{
			start_online_host_game(3);
		}
		break;
	}
}

void control::handle_key(int key)
{
	if (key == VK_ESCAPE)
	{
		if (current_page == Page::Main)
		{
			running = false;
		}
		else if (current_page == Page::SingleMode || current_page == Page::DoubleMode || current_page == Page::Rules)
		{
			current_page = Page::Main;
			draw_current_page();
		}
		else if (current_page == Page::DoubleMap)
		{
			current_page = Page::DoubleMode;
			draw_current_page();
		}
		else if (current_page == Page::OnlineMode)
		{
			current_page = Page::Main;
			draw_current_page();
		}
		else if (current_page == Page::OnlineMap)
		{
			current_page = Page::OnlineMode;
			draw_current_page();
		}
		else
		{
			current_page = Page::SingleMode;
			draw_current_page();
		}
	}
}

void control::start_single_game(int map_id)
{
	GameResult result = GameResult::None;
	const wchar_t* version = current_single_title();
	const wchar_t* selected_map_name = map_name(map_id);
	const char* history_key = current_single_history_key();
	const char* selected_map_key = map_history_key(map_id);

	do
	{
		wall game_wall(map_id);
		food game_food;
		ExMessage game_msg;
		int final_score = 0;
		int history_best = history.get_best_score(history_key, selected_map_key, HISTORY_USER);

		switch (current_single_mode)
		{
		case SingleMode::Original:
		{
			Snake_original snake;
			result = game.original_game(snake, game_wall, game_food, game_msg, game_menu, version, selected_map_name, HISTORY_USER_TEXT, history_best);
			final_score = snake.get_score();
			break;
		}
		case SingleMode::Advanced:
		{
			Snake_advanced snake;
			result = game.advanced_game(snake, game_wall, game_food, game_msg, game_menu, version, selected_map_name, HISTORY_USER_TEXT, history_best);
			final_score = snake.get_score();
			break;
		}
		case SingleMode::Superior:
		{
			Snake_superior snake;
			result = game.superior_game(snake, game_wall, game_food, game_msg, game_menu, version, selected_map_name, HISTORY_USER_TEXT, history_best);
			final_score = snake.get_score();
			break;
		}
		}
		history.add_record(history_key, selected_map_key, HISTORY_USER, final_score);
	} while (result == GameResult::Restart && running);

	if (result == GameResult::Exit)
	{
		running = false;
		return;
	}

	draw_current_page();
}

void control::start_double_game(int map_id)
{
	GameResult result = GameResult::None;
	const wchar_t* version = current_double_title();
	const wchar_t* selected_map_name = map_name(map_id);

	do
	{
		wall game_wall(map_id);
		food game_food;
		ExMessage game_msg;

		if (current_double_mode == DoubleMode::OneLife)
		{
			Snake_original player1;
			Snake_original player2;
			result = game.double_game(player1, player2, game_wall, game_food, game_msg, game_menu, version, selected_map_name);
		}
		else
		{
			Snake_superior player1;
			Snake_superior player2;
			result = game.double_multi_life_game(player1, player2, game_wall, game_food, game_msg, game_menu, version, selected_map_name);
		}
	} while (result == GameResult::Restart && running);

	if (result == GameResult::Exit)
	{
		running = false;
		return;
	}

	draw_current_page();
}

void control::start_online_host_game(int map_id)
{
	char ip[64] = { 0 };
	char name[40] = { 0 };
	char roomName[40] = { 0 };
	if (!prompt_network_base(ip, 64, name, 40) ||
		!prompt_narrow_text(L"\u521b\u5efa\u623f\u95f4", L"\u8bf7\u8f93\u5165\u623f\u95f4\u540d", L"snake_room", roomName, 40))
	{
		draw_current_page();
		return;
	}

	NetworkHelper::ClientHelper client;
	if (!client.connectToServer(ip, 10001, name))
	{
		MessageBox(GetHWnd(), L"\u8fde\u63a5\u670d\u52a1\u5668\u5931\u8d25", L"\u7ebf\u4e0a\u53cc\u4eba", MB_OK);
		draw_current_page();
		return;
	}

	unsigned int roomId = 0;
	if (!client.hostNewRoom(roomName, roomId))
	{
		MessageBox(GetHWnd(), L"\u521b\u5efa\u623f\u95f4\u5931\u8d25", L"\u7ebf\u4e0a\u53cc\u4eba", MB_OK);
		draw_current_page();
		return;
	}

	wchar_t roomText[96];
	swprintf_s(roomText, 96, L"\u623f\u95f4\u53f7\uff1a%u\n\u8bf7\u8ba9\u53e6\u4e00\u540d\u73a9\u5bb6\u52a0\u5165", roomId);
	MessageBox(GetHWnd(), roomText, L"\u623f\u95f4\u5df2\u521b\u5efa", MB_OK);

	GameResult result = GameResult::None;
	do
	{
		wall game_wall(map_id);
		food game_food;
		ExMessage game_msg;
		Snake_superior player1;
		Snake_superior player2;
		result = game.online_double_host_game(player1, player2, game_wall, game_food, game_msg, game_menu, client, roomId, map_id, current_double_mode == DoubleMode::MultiLife);
	} while (result == GameResult::Restart && running);

	client.disconnectFromRoom();
	client.disconnectFromServer();

	if (result == GameResult::Exit)
	{
		running = false;
		return;
	}

	draw_current_page();
}

void control::start_online_client_game()
{
	char ip[64] = { 0 };
	char name[40] = { 0 };
	unsigned int roomId = 0;
	if (!prompt_network_base(ip, 64, name, 40) || !prompt_room_id(roomId))
	{
		draw_current_page();
		return;
	}

	NetworkHelper::ClientHelper client;
	if (!client.connectToServer(ip, 10001, name))
	{
		MessageBox(GetHWnd(), L"\u8fde\u63a5\u670d\u52a1\u5668\u5931\u8d25", L"\u7ebf\u4e0a\u53cc\u4eba", MB_OK);
		draw_current_page();
		return;
	}

	if (!client.connectToRoom(roomId))
	{
		MessageBox(GetHWnd(), L"\u52a0\u5165\u623f\u95f4\u5931\u8d25", L"\u7ebf\u4e0a\u53cc\u4eba", MB_OK);
		draw_current_page();
		return;
	}

	GameResult result = GameResult::None;
	do
	{
		wall game_wall(1);
		ExMessage game_msg;
		result = game.online_double_client_game(game_wall, game_msg, game_menu, client);
	} while (result == GameResult::Restart && running);

	client.disconnectFromRoom();
	client.disconnectFromServer();

	if (result == GameResult::Exit)
	{
		running = false;
		return;
	}

	draw_current_page();
}

control::Button control::make_button(double x, double y, double width, double height) const
{
	Button button;
	button.x = static_cast<int>(x * WINDOW_WIDTH / 1280.0 + 0.5);
	button.y = static_cast<int>(y * WINDOW_HEIGHT / 720.0 + 0.5);
	button.width = static_cast<int>(width * WINDOW_WIDTH / 1280.0 + 0.5);
	button.height = static_cast<int>(height * WINDOW_HEIGHT / 720.0 + 0.5);
	return button;
}

bool control::hit_button(const Button& button, int x, int y) const
{
	return x >= button.x &&
		x <= button.x + button.width &&
		y >= button.y &&
		y <= button.y + button.height;
}

const wchar_t* control::current_single_title() const
{
	switch (current_single_mode)
	{
	case SingleMode::Original:
		return L"\u57fa\u7840\u7248";
	case SingleMode::Advanced:
		return L"\u8fdb\u9636\u7248";
	case SingleMode::Superior:
		return L"\u9ad8\u7ea7\u7248";
	}

	return L"";
}

const wchar_t* control::current_double_title() const
{
	switch (current_double_mode)
	{
	case DoubleMode::OneLife:
		return L"\u4e00\u547d\u901f\u901a";
	case DoubleMode::MultiLife:
		return L"\u591a\u547d\u901f\u901a";
	}

	return L"";
}

const wchar_t* control::current_online_title() const
{
	switch (current_double_mode)
	{
	case DoubleMode::OneLife:
		return L"\u7ebf\u4e0a\u4e00\u547d\u901f\u901a";
	case DoubleMode::MultiLife:
		return L"\u7ebf\u4e0a\u591a\u547d\u901f\u901a";
	}

	return L"";
}

const char* control::current_single_history_key() const
{
	switch (current_single_mode)
	{
	case SingleMode::Original:
		return "original";
	case SingleMode::Advanced:
		return "advanced";
	case SingleMode::Superior:
		return "superior";
	}

	return "";
}

const char* control::map_history_key(int map_id) const
{
	switch (map_id)
	{
	case 1:
		return "map1_void";
	case 2:
		return "map2_wall";
	case 3:
		return "map3_cross_city";
	}

	return "";
}

const wchar_t* control::map_name(int map_id) const
{
	switch (map_id)
	{
	case 1:
		return L"\u865a\u65e0";
	case 2:
		return L"\u56f4\u5899";
	case 3:
		return L"\u5341\u5b57\u4e4b\u57ce";
	}

	return L"";
}
