#include"game.h"
#include"snake.h"
#include"rule.h"
#include <windows.h>
#include<graphics.h>
#include<ctime>
#include"menu.h"

namespace
{
	struct GameButton
	{
		int left;
		int top;
		int right;
		int bottom;
	};

	const GameButton RESTART_BUTTON = { 674, 562, 834, 616 };
	const GameButton BACK_BUTTON = { 880, 562, 1020, 616 };

	bool same_point(const Point& left, const Point& right)
	{
		return left.x == right.x && left.y == right.y;
	}

	bool hit_button(const GameButton& button, int x, int y)
	{
		return x >= button.left && x <= button.right && y >= button.top && y <= button.bottom;
	}

	bool is_double_block_cell(char cell)
	{
		return cell == '#' || cell == '@' || cell == '*' || cell == '&' || cell == '+';
	}

	bool will_hit_block(wall& wall, const Point& next)
	{
		if (next.x <= 0 || next.x >= 39 || next.y <= 0 || next.y >= 39)
		{
			return true;
		}
		return is_double_block_cell(wall.map[next.y][next.x]);
	}

	void ensure_food(wall& wall, food& food)
	{
		food.get_count(wall);
		while (food.food_count < 1)
		{
			food.generate_food(wall);
			food.get_count(wall);
		}
	}

	GameResult read_game_action(ExMessage& msg)
	{
		while (peekmessage(&msg, EX_MOUSE | EX_WINDOW))
		{
			if (msg.message == WM_CLOSE)
			{
				return GameResult::Exit;
			}
			if (msg.message == WM_LBUTTONDOWN)
			{
				if (hit_button(RESTART_BUTTON, msg.x, msg.y))
				{
					return GameResult::Restart;
				}
				if (hit_button(BACK_BUTTON, msg.x, msg.y))
				{
					return GameResult::Back;
				}
			}
		}

		return GameResult::None;
	}

	GameResult wait_for_game_choice(ExMessage& msg)
	{
		while (true)
		{
			GameResult action = read_game_action(msg);
			if (action != GameResult::None)
			{
				return action;
			}

			Sleep(10);
		}
	}

	const wchar_t* get_double_result(bool player1Dead, bool player2Dead)
	{
		if (player1Dead && player2Dead)
		{
			return L"\u53cc\u65b9\u540c\u65f6\u6b7b\u4ea1\uff0c\u5e73\u5c40";
		}
		if (player1Dead)
		{
			return L"player2 \u83b7\u80dc";
		}
		if (player2Dead)
		{
			return L"player1 \u83b7\u80dc";
		}
		return L"";
	}

	const wchar_t* get_life_result(int player1Lives, int player2Lives)
	{
		if (player1Lives < 1 && player2Lives < 1)
		{
			return L"\u53cc\u65b9\u751f\u547d\u7528\u5c3d\uff0c\u5e73\u5c40";
		}
		if (player1Lives < 1)
		{
			return L"player2 \u83b7\u80dc";
		}
		if (player2Lives < 1)
		{
			return L"player1 \u83b7\u80dc";
		}
		return L"";
	}

	int get_display_history_best(int historyBest, int score)
	{
		return score > historyBest ? score : historyBest;
	}
}

Game::Game()
{
}

Game::~Game()
{
}

GameResult Game::original_game(Snake_original& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest)
{
	BeginBatchDraw();
	ensure_food(wall, food);

	bool gameOver = false;
	while (!gameOver)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		snake.get_direction();
		if (!snake.move(wall, food) || snake.if_die(wall))
		{
			gameOver = true;
		}

		ensure_food(wall, food);
		menu.show_single_game(wall, version, mapName, userName, get_display_history_best(historyBest, snake.get_score()), snake.get_score(), snake.get_length(), food.food_count, -1, gameOver);
		FlushBatchDraw();

		if (!gameOver)
		{
			Sleep(100);
		}
	}

	GameResult result = wait_for_game_choice(msg);
	EndBatchDraw();
	return result;
}

GameResult Game::advanced_game(Snake_advanced& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest)
{
	BeginBatchDraw();
	ensure_food(wall, food);

	bool gameOver = false;
	while (!gameOver)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		snake.get_direction();
		if (!snake.move(wall, food) || snake.if_die(wall))
		{
			snake.snake_change_to_wall(wall);
			if (!snake.generate_new_snake(wall))
			{
				gameOver = true;
			}
		}

		ensure_food(wall, food);
		menu.show_single_game(wall, version, mapName, userName, get_display_history_best(historyBest, snake.get_score()), snake.get_score(), snake.get_length(), food.food_count, -1, gameOver);
		FlushBatchDraw();

		if (!gameOver)
		{
			Sleep(100);
		}
	}

	GameResult result = wait_for_game_choice(msg);
	EndBatchDraw();
	return result;
}

GameResult Game::superior_game(Snake_superior& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest)
{
	BeginBatchDraw();
	ensure_food(wall, food);

	bool gameOver = false;
	while (!gameOver)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		snake.get_direction();
		if (!snake.move(wall, food) || snake.if_die(wall))
		{
			snake.times--;

			if (snake.times < 1)
			{
				gameOver = true;
			}
			else
			{
				snake.snake_to_food(wall, food);
				if (!snake.generate_new_snake(wall))
				{
					gameOver = true;
				}
			}
		}

		ensure_food(wall, food);
		menu.show_single_game(wall, version, mapName, userName, get_display_history_best(historyBest, snake.get_score()), snake.get_score(), snake.get_length(), food.food_count, snake.times, gameOver);
		FlushBatchDraw();

		if (!gameOver)
		{
			Sleep(100);
		}
	}

	GameResult result = wait_for_game_choice(msg);
	EndBatchDraw();
	return result;
}

GameResult Game::double_game(Snake_original& player1, Snake_original& player2, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName)
{
	player1.reset({ 5, 3 }, RIGHT, '@', '*');
	player2.reset({ 34, 36 }, LEFT, '&', '+');
	player1.snake_to_wall(wall);
	player2.snake_to_wall(wall);

	BeginBatchDraw();
	ensure_food(wall, food);

	bool player1Dead = false;
	bool player2Dead = false;

	while (!player1Dead && !player2Dead)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		player1.get_direction_by_keys('W', 'S', 'A', 'D');
		player2.get_direction_by_keys(VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT);

		Point player1Next = player1.get_next_head();
		Point player2Next = player2.get_next_head();
		Point player1Head = player1.get_head();
		Point player2Head = player2.get_head();

		player1Dead = will_hit_block(wall, player1Next);
		player2Dead = will_hit_block(wall, player2Next);

		if (same_point(player1Next, player2Next) ||
			(same_point(player1Next, player2Head) && same_point(player2Next, player1Head)))
		{
			player1Dead = true;
			player2Dead = true;
		}

		if (!player1Dead && !player2Dead)
		{
			if (!player1.move(wall, food))
			{
				player1Dead = true;
			}
			if (!player2.move(wall, food))
			{
				player2Dead = true;
			}
		}

		ensure_food(wall, food);
		menu.show_double_game(
			wall,
			version,
			mapName,
			player1.get_score(),
			player1.get_length(),
			player1Dead ? 0 : 1,
			player2.get_score(),
			player2.get_length(),
			player2Dead ? 0 : 1,
			food.food_count,
			get_double_result(player1Dead, player2Dead));

		FlushBatchDraw();

		if (!player1Dead && !player2Dead)
		{
			Sleep(100);
		}
	}

	GameResult result = wait_for_game_choice(msg);
	EndBatchDraw();
	return result;
}

GameResult Game::double_multi_life_game(Snake_superior& player1, Snake_superior& player2, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName)
{
	player1.times = 3;
	player2.times = 3;
	player1.reset({ 5, 3 }, RIGHT, '@', '*');
	player2.reset({ 34, 36 }, LEFT, '&', '+');
	player1.snake_to_wall(wall);
	player2.snake_to_wall(wall);

	BeginBatchDraw();
	ensure_food(wall, food);

	bool gameOver = false;
	while (!gameOver)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		player1.get_direction_by_keys('W', 'S', 'A', 'D');
		player2.get_direction_by_keys(VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT);

		Point player1Next = player1.get_next_head();
		Point player2Next = player2.get_next_head();
		Point player1Head = player1.get_head();
		Point player2Head = player2.get_head();

		bool player1Dead = will_hit_block(wall, player1Next);
		bool player2Dead = will_hit_block(wall, player2Next);

		if (same_point(player1Next, player2Next) ||
			(same_point(player1Next, player2Head) && same_point(player2Next, player1Head)))
		{
			player1Dead = true;
			player2Dead = true;
		}

		if (player1Dead)
		{
			player1.times--;
			player1.snake_to_food(wall, food);
		}
		if (player2Dead)
		{
			player2.times--;
			player2.snake_to_food(wall, food);
		}

		if (!player1Dead)
		{
			if (!player1.move(wall, food))
			{
				player1.times--;
				player1.snake_to_food(wall, food);
				player1Dead = true;
			}
		}
		if (!player2Dead)
		{
			if (!player2.move(wall, food))
			{
				player2.times--;
				player2.snake_to_food(wall, food);
				player2Dead = true;
			}
		}

		if (player1Dead && player1.times > 0 && !player1.generate_new_snake(wall))
		{
			player1.times = 0;
		}
		if (player2Dead && player2.times > 0 && !player2.generate_new_snake(wall))
		{
			player2.times = 0;
		}

		gameOver = player1.times < 1 || player2.times < 1;

		ensure_food(wall, food);
		menu.show_double_game(
			wall,
			version,
			mapName,
			player1.get_score(),
			player1.get_length(),
			player1.times,
			player2.get_score(),
			player2.get_length(),
			player2.times,
			food.food_count,
			gameOver ? get_life_result(player1.times, player2.times) : L"");

		FlushBatchDraw();

		if (!gameOver)
		{
			Sleep(100);
		}
	}

	GameResult result = wait_for_game_choice(msg);
	EndBatchDraw();
	return result;
}
