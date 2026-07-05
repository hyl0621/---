#pragma once

#include "rule.h"

#include <cstdint>
#include <string>

constexpr int ONLINE_MAP_ROWS = 40;
constexpr int ONLINE_MAP_COLS = 40;
constexpr int ONLINE_MAP_CELLS = ONLINE_MAP_ROWS * ONLINE_MAP_COLS;

enum class OnlinePlayerAction
{
	None = 0,
	Restart = 1,
	Back = 2
};

struct OnlineStateFrame
{
	uint32_t tick = 0;
	int ruleMode = 1;
	int mapId = 1;
	bool gameOver = false;
	int player1Score = 0;
	int player1Length = 0;
	int player1Lives = 1;
	int player2Score = 0;
	int player2Length = 0;
	int player2Lives = 1;
	int foodCount = 0;
	int resultCode = 0;
	std::string mapData;
};

std::string build_online_input_message(char direction, OnlinePlayerAction action);
bool parse_online_input_message(const char* content, uint32_t length, char& direction, OnlinePlayerAction& action);

std::string build_online_state_message(const OnlineStateFrame& frame);
bool parse_online_state_message(const char* content, uint32_t length, OnlineStateFrame& frame);

std::string build_online_map_data(const wall& game_wall);
bool apply_online_map_data(wall& game_wall, const std::string& mapData);
