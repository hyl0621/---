#pragma once
#include"menu.h"
#include"game.h"
#include"history.h"
#include"snake.h"
#include"rule.h"
#include <graphics.h>
#include <windows.h>
class control
{
public:
	control();
	~control();
	void run();

private:
	enum class Page
	{
		Main,
		SingleMode,
		OriginalMap,
		AdvancedMap,
		SuperiorMap,
		DoubleMode,
		DoubleMap,
		OnlineMode,
		OnlineMap,
		Rules
	};

	enum class SingleMode
	{
		Original,
		Advanced,
		Superior
	};

	enum class DoubleMode
	{
		OneLife,
		MultiLife
	};

	struct Button
	{
		int x;
		int y;
		int width;
		int height;
	};

	menu game_menu;
	Game game;
	HistoryManager history;
	ExMessage msg;
	Page current_page;
	SingleMode current_single_mode;
	DoubleMode current_double_mode;
	bool running;

	void draw_current_page();
	void handle_click(int x, int y);
	void handle_key(int key);
	void start_single_game(int map_id);
	void start_double_game(int map_id);
	void start_online_host_game(int map_id);
	void start_online_client_game();

	Button make_button(double x, double y, double width, double height) const;
	bool hit_button(const Button& button, int x, int y) const;
	const wchar_t* current_single_title() const;
	const wchar_t* current_double_title() const;
	const wchar_t* current_online_title() const;
	const char* current_single_history_key() const;
	const char* map_history_key(int map_id) const;
	const wchar_t* map_name(int map_id) const;
};
