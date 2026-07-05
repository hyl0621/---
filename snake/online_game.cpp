#include "Client.h"

#include "game.h"
#include "online_protocol.h"

#include <cwchar>
#include <string>
#include <windows.h>

namespace
{
	const int ONLINE_RULE_ONE_LIFE = 1;
	const int ONLINE_RULE_MULTI_LIFE = 2;

	const int RESULT_NONE = 0;
	const int RESULT_PLAYER1_WIN = 1;
	const int RESULT_PLAYER2_WIN = 2;
	const int RESULT_DRAW = 3;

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

	bool will_hit_block(wall& game_wall, const Point& next)
	{
		if (next.x <= 0 || next.x >= 39 || next.y <= 0 || next.y >= 39)
		{
			return true;
		}
		return is_double_block_cell(game_wall.map[next.y][next.x]);
	}

	void ensure_food(wall& game_wall, food& game_food)
	{
		game_food.get_count(game_wall);
		while (game_food.food_count < 1)
		{
			game_food.generate_food(game_wall);
			game_food.get_count(game_wall);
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

	char direction_to_char(Diretion direction)
	{
		switch (direction)
		{
		case UP:
			return 'U';
		case DOWN:
			return 'D';
		case LEFT:
			return 'L';
		case RIGHT:
			return 'R';
		}
		return 0;
	}

	Diretion char_to_direction(char direction)
	{
		switch (direction)
		{
		case 'U':
			return UP;
		case 'D':
			return DOWN;
		case 'L':
			return LEFT;
		case 'R':
			return RIGHT;
		}
		return RIGHT;
	}

	char read_player1_direction()
	{
		if (GetAsyncKeyState('W') & 0x8000) return 'U';
		if (GetAsyncKeyState('S') & 0x8000) return 'D';
		if (GetAsyncKeyState('A') & 0x8000) return 'L';
		if (GetAsyncKeyState('D') & 0x8000) return 'R';
		return 0;
	}

	char read_player2_direction()
	{
		if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000)) return 'U';
		if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000)) return 'D';
		if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000)) return 'L';
		if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000)) return 'R';
		return 0;
	}

	const wchar_t* online_version_title(int ruleMode)
	{
		return ruleMode == ONLINE_RULE_MULTI_LIFE ? L"\u7ebf\u4e0a\u591a\u547d\u901f\u901a" : L"\u7ebf\u4e0a\u4e00\u547d\u901f\u901a";
	}

	const wchar_t* online_map_name(int mapId)
	{
		switch (mapId)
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

	const wchar_t* online_result_text(int resultCode)
	{
		switch (resultCode)
		{
		case RESULT_PLAYER1_WIN:
			return L"player1 \u83b7\u80dc";
		case RESULT_PLAYER2_WIN:
			return L"player2 \u83b7\u80dc";
		case RESULT_DRAW:
			return L"\u53cc\u65b9\u540c\u65f6\u5931\u8d25\uff0c\u5e73\u5c40";
		}
		return L"";
	}

	int get_double_result_code(bool player1Dead, bool player2Dead)
	{
		if (player1Dead && player2Dead)
		{
			return RESULT_DRAW;
		}
		if (player1Dead)
		{
			return RESULT_PLAYER2_WIN;
		}
		if (player2Dead)
		{
			return RESULT_PLAYER1_WIN;
		}
		return RESULT_NONE;
	}

	int get_life_result_code(int player1Lives, int player2Lives)
	{
		if (player1Lives < 1 && player2Lives < 1)
		{
			return RESULT_DRAW;
		}
		if (player1Lives < 1)
		{
			return RESULT_PLAYER2_WIN;
		}
		if (player2Lives < 1)
		{
			return RESULT_PLAYER1_WIN;
		}
		return RESULT_NONE;
	}

	OnlineStateFrame make_state_frame(
		wall& game_wall,
		food& game_food,
		Snake_superior& player1,
		Snake_superior& player2,
		uint32_t tick,
		int ruleMode,
		int mapId,
		bool gameOver,
		int resultCode)
	{
		OnlineStateFrame frame;
		frame.tick = tick;
		frame.ruleMode = ruleMode;
		frame.mapId = mapId;
		frame.gameOver = gameOver;
		frame.player1Score = player1.get_score();
		frame.player1Length = player1.get_length();
		frame.player1Lives = ruleMode == ONLINE_RULE_MULTI_LIFE ? player1.times : (resultCode == RESULT_PLAYER2_WIN ? 0 : 1);
		frame.player2Score = player2.get_score();
		frame.player2Length = player2.get_length();
		frame.player2Lives = ruleMode == ONLINE_RULE_MULTI_LIFE ? player2.times : (resultCode == RESULT_PLAYER1_WIN ? 0 : 1);
		frame.foodCount = game_food.food_count;
		frame.resultCode = resultCode;
		frame.mapData = build_online_map_data(game_wall);
		return frame;
	}

	void send_state_frame(NetworkHelper::ClientHelper& client, const OnlineStateFrame& frame)
	{
		const std::string message = build_online_state_message(frame);
		if (!client.sendMsg(message.c_str()))
		{
			client.clearSend();
		}
	}

	void read_host_messages(NetworkHelper::ClientHelper& client, char& remoteDirection, GameResult& remoteAction)
	{
		NetworkHelper::msg_package_t messages;
		if (!client.recvMsg(messages))
		{
			return;
		}

		for (uint32_t i = 0; i < messages.msgNum; ++i)
		{
			char direction = 0;
			OnlinePlayerAction action = OnlinePlayerAction::None;
			if (parse_online_input_message(messages.msgs[i]->msgContent, messages.msgs[i]->msgLen, direction, action))
			{
				if (direction == 'U' || direction == 'D' || direction == 'L' || direction == 'R')
				{
					remoteDirection = direction;
				}
				if (action == OnlinePlayerAction::Restart)
				{
					remoteAction = GameResult::Restart;
				}
				else if (action == OnlinePlayerAction::Back)
				{
					remoteAction = GameResult::Back;
				}
			}
		}
	}

	bool read_client_state(NetworkHelper::ClientHelper& client, OnlineStateFrame& frame)
	{
		bool updated = false;
		NetworkHelper::msg_package_t messages;
		if (!client.recvMsg(messages))
		{
			return false;
		}

		for (uint32_t i = 0; i < messages.msgNum; ++i)
		{
			OnlineStateFrame parsed;
			if (parse_online_state_message(messages.msgs[i]->msgContent, messages.msgs[i]->msgLen, parsed))
			{
				frame = parsed;
				updated = true;
			}
		}

		return updated;
	}

	void send_client_input(NetworkHelper::ClientHelper& client, char direction, OnlinePlayerAction action)
	{
		const std::string message = build_online_input_message(direction, action);
		if (!client.sendMsg(message.c_str()))
		{
			client.clearSend();
		}
	}
}

GameResult Game::online_double_host_game(Snake_superior& player1, Snake_superior& player2, wall& game_wall, food& game_food, ExMessage& msg, menu& game_menu, NetworkHelper::ClientHelper& client, unsigned int roomId, int mapId, bool multiLife)
{
	const int ruleMode = multiLife ? ONLINE_RULE_MULTI_LIFE : ONLINE_RULE_ONE_LIFE;

	player1.times = 3;
	player2.times = 3;
	player1.reset({ 5, 3 }, RIGHT, '@', '*');
	player2.reset({ 34, 36 }, LEFT, '&', '+');
	player1.snake_to_wall(game_wall);
	player2.snake_to_wall(game_wall);
	ensure_food(game_wall, game_food);

	BeginBatchDraw();

	wchar_t waitingText[96];
	swprintf_s(waitingText, 96, L"\u623f\u95f4\u53f7\uff1a%u\n\u7b49\u5f85\u7b2c 2 \u540d\u73a9\u5bb6\u52a0\u5165", roomId);

	while (true)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		NetworkHelper::room_t room;
		if (client.getRoomInfo(roomId, room) && room.existing >= 2)
		{
			break;
		}
		client.clearSend();

		game_menu.show_double_game(game_wall, online_version_title(ruleMode), online_map_name(mapId), 0, 3, multiLife ? 3 : 1, 0, 3, multiLife ? 3 : 1, game_food.food_count, waitingText);
		FlushBatchDraw();
		Sleep(200);
	}

	bool gameOver = false;
	int resultCode = RESULT_NONE;
	uint32_t tick = 0;
	char remoteDirection = direction_to_char(LEFT);

	while (!gameOver)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		GameResult remoteAction = GameResult::None;
		read_host_messages(client, remoteDirection, remoteAction);
		if (remoteAction != GameResult::None)
		{
			EndBatchDraw();
			return remoteAction;
		}

		const char hostDirection = read_player1_direction();
		if (hostDirection != 0)
		{
			player1.set_direction(char_to_direction(hostDirection));
		}
		if (remoteDirection != 0)
		{
			player2.set_direction(char_to_direction(remoteDirection));
		}

		Point player1Next = player1.get_next_head();
		Point player2Next = player2.get_next_head();
		Point player1Head = player1.get_head();
		Point player2Head = player2.get_head();

		bool player1Dead = will_hit_block(game_wall, player1Next);
		bool player2Dead = will_hit_block(game_wall, player2Next);

		if (same_point(player1Next, player2Next) ||
			(same_point(player1Next, player2Head) && same_point(player2Next, player1Head)))
		{
			player1Dead = true;
			player2Dead = true;
		}

		if (!multiLife)
		{
			if (!player1Dead && !player2Dead)
			{
				if (!player1.move(game_wall, game_food))
				{
					player1Dead = true;
				}
				if (!player2.move(game_wall, game_food))
				{
					player2Dead = true;
				}
			}
			gameOver = player1Dead || player2Dead;
			resultCode = get_double_result_code(player1Dead, player2Dead);
		}
		else
		{
			if (player1Dead)
			{
				player1.times--;
				player1.snake_to_food(game_wall, game_food);
			}
			if (player2Dead)
			{
				player2.times--;
				player2.snake_to_food(game_wall, game_food);
			}

			if (!player1Dead && !player1.move(game_wall, game_food))
			{
				player1.times--;
				player1.snake_to_food(game_wall, game_food);
				player1Dead = true;
			}
			if (!player2Dead && !player2.move(game_wall, game_food))
			{
				player2.times--;
				player2.snake_to_food(game_wall, game_food);
				player2Dead = true;
			}

			if (player1Dead && player1.times > 0 && !player1.generate_new_snake(game_wall))
			{
				player1.times = 0;
			}
			if (player2Dead && player2.times > 0 && !player2.generate_new_snake(game_wall))
			{
				player2.times = 0;
			}

			gameOver = player1.times < 1 || player2.times < 1;
			resultCode = gameOver ? get_life_result_code(player1.times, player2.times) : RESULT_NONE;
		}

		ensure_food(game_wall, game_food);
		OnlineStateFrame frame = make_state_frame(game_wall, game_food, player1, player2, ++tick, ruleMode, mapId, gameOver, resultCode);
		send_state_frame(client, frame);

		game_menu.show_double_game(
			game_wall,
			online_version_title(ruleMode),
			online_map_name(mapId),
			frame.player1Score,
			frame.player1Length,
			frame.player1Lives,
			frame.player2Score,
			frame.player2Length,
			frame.player2Lives,
			frame.foodCount,
			online_result_text(frame.resultCode));
		FlushBatchDraw();

		if (!gameOver)
		{
			Sleep(100);
		}
	}

	while (true)
	{
		GameResult action = read_game_action(msg);
		if (action != GameResult::None)
		{
			EndBatchDraw();
			return action;
		}

		GameResult remoteAction = GameResult::None;
		read_host_messages(client, remoteDirection, remoteAction);
		if (remoteAction != GameResult::None)
		{
			EndBatchDraw();
			return remoteAction;
		}

		OnlineStateFrame frame = make_state_frame(game_wall, game_food, player1, player2, ++tick, ruleMode, mapId, true, resultCode);
		send_state_frame(client, frame);
		Sleep(100);
	}
}

GameResult Game::online_double_client_game(wall& game_wall, ExMessage& msg, menu& game_menu, NetworkHelper::ClientHelper& client)
{
	BeginBatchDraw();

	OnlineStateFrame frame;
	bool hasFrame = false;
	char lastDirection = 0;

	while (true)
	{
		GameResult action = read_game_action(msg);
		if (action == GameResult::Restart)
		{
			send_client_input(client, 0, OnlinePlayerAction::Restart);
			EndBatchDraw();
			return action;
		}
		if (action == GameResult::Back || action == GameResult::Exit)
		{
			send_client_input(client, 0, OnlinePlayerAction::Back);
			EndBatchDraw();
			return action;
		}

		const char direction = read_player2_direction();
		if (direction != 0 && direction != lastDirection)
		{
			send_client_input(client, direction, OnlinePlayerAction::None);
			lastDirection = direction;
		}

		if (read_client_state(client, frame))
		{
			if (apply_online_map_data(game_wall, frame.mapData))
			{
				hasFrame = true;
			}
		}

		if (hasFrame)
		{
			game_menu.show_double_game(
				game_wall,
				online_version_title(frame.ruleMode),
				online_map_name(frame.mapId),
				frame.player1Score,
				frame.player1Length,
				frame.player1Lives,
				frame.player2Score,
				frame.player2Length,
				frame.player2Lives,
				frame.foodCount,
				frame.gameOver ? online_result_text(frame.resultCode) : L"");
		}
		else
		{
			game_menu.show_double_game(game_wall, L"\u7ebf\u4e0a\u53cc\u4eba", L"", 0, 0, 0, 0, 0, 0, 0, L"\u5df2\u8fde\u63a5\uff0c\u7b49\u5f85\u623f\u4e3b\u5f00\u59cb\u540c\u6b65");
		}

		FlushBatchDraw();
		Sleep(30);
	}
}
