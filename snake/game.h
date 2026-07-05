#pragma once

#include"snake.h"
#include"rule.h"
#include"menu.h"

namespace NetworkHelper
{
	class ClientHelper;
}

enum class GameResult
{
	None,
	Restart,
	Back,
	Exit
};

class Game
{
public:
	Game();
	~Game();
	GameResult original_game(Snake_original& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest);
	GameResult advanced_game(Snake_advanced& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest);
	GameResult superior_game(Snake_superior& snake, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName, const wchar_t* userName, int historyBest);
	GameResult double_game(Snake_original& player1, Snake_original& player2, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName);
	GameResult double_multi_life_game(Snake_superior& player1, Snake_superior& player2, wall& wall, food& food, ExMessage& msg, menu& menu, const wchar_t* version, const wchar_t* mapName);
	GameResult online_double_host_game(Snake_superior& player1, Snake_superior& player2, wall& wall, food& food, ExMessage& msg, menu& menu, NetworkHelper::ClientHelper& client, unsigned int roomId, int mapId, bool multiLife);
	GameResult online_double_client_game(wall& wall, ExMessage& msg, menu& menu, NetworkHelper::ClientHelper& client);
};
