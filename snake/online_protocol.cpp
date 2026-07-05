#include "online_protocol.h"

#include <cstdlib>
#include <sstream>
#include <vector>

namespace
{
	const char* INPUT_PREFIX = "SNAKE_INPUT";
	const char* STATE_PREFIX = "SNAKE_STATE";

	std::string make_message_text(const char* content, uint32_t length)
	{
		if (content == nullptr || length == 0)
		{
			return "";
		}

		std::string text(content, content + length);
		while (!text.empty() && text.back() == '\0')
		{
			text.pop_back();
		}
		return text;
	}

	bool read_int(const std::string& text, int& value)
	{
		char* end = nullptr;
		const long parsed = std::strtol(text.c_str(), &end, 10);
		if (end == text.c_str() || *end != '\0')
		{
			return false;
		}
		value = static_cast<int>(parsed);
		return true;
	}

	bool read_uint32(const std::string& text, uint32_t& value)
	{
		int parsed = 0;
		if (!read_int(text, parsed) || parsed < 0)
		{
			return false;
		}
		value = static_cast<uint32_t>(parsed);
		return true;
	}

	std::vector<std::string> split_with_tail(const std::string& text, int separatorCount)
	{
		std::vector<std::string> parts;
		size_t start = 0;
		for (int i = 0; i < separatorCount; ++i)
		{
			const size_t separator = text.find('|', start);
			if (separator == std::string::npos)
			{
				return {};
			}
			parts.push_back(text.substr(start, separator - start));
			start = separator + 1;
		}
		parts.push_back(text.substr(start));
		return parts;
	}
}

std::string build_online_input_message(char direction, OnlinePlayerAction action)
{
	std::ostringstream output;
	output << INPUT_PREFIX << '|' << direction << '|' << static_cast<int>(action);
	return output.str();
}

bool parse_online_input_message(const char* content, uint32_t length, char& direction, OnlinePlayerAction& action)
{
	const std::string text = make_message_text(content, length);
	std::vector<std::string> parts = split_with_tail(text, 2);
	if (parts.size() != 3 || parts[0] != INPUT_PREFIX || parts[1].empty())
	{
		return false;
	}

	int actionValue = 0;
	if (!read_int(parts[2], actionValue) || actionValue < 0 || actionValue > 2)
	{
		return false;
	}

	direction = parts[1][0];
	action = static_cast<OnlinePlayerAction>(actionValue);
	return true;
}

std::string build_online_state_message(const OnlineStateFrame& frame)
{
	std::ostringstream output;
	output << STATE_PREFIX << '|'
		<< frame.tick << '|'
		<< frame.ruleMode << '|'
		<< frame.mapId << '|'
		<< (frame.gameOver ? 1 : 0) << '|'
		<< frame.player1Score << '|'
		<< frame.player1Length << '|'
		<< frame.player1Lives << '|'
		<< frame.player2Score << '|'
		<< frame.player2Length << '|'
		<< frame.player2Lives << '|'
		<< frame.foodCount << '|'
		<< frame.resultCode << '|'
		<< frame.mapData;
	return output.str();
}

bool parse_online_state_message(const char* content, uint32_t length, OnlineStateFrame& frame)
{
	const std::string text = make_message_text(content, length);
	std::vector<std::string> parts = split_with_tail(text, 13);
	if (parts.size() != 14 || parts[0] != STATE_PREFIX)
	{
		return false;
	}

	uint32_t tick = 0;
	int gameOver = 0;
	if (!read_uint32(parts[1], tick) ||
		!read_int(parts[2], frame.ruleMode) ||
		!read_int(parts[3], frame.mapId) ||
		!read_int(parts[4], gameOver) ||
		!read_int(parts[5], frame.player1Score) ||
		!read_int(parts[6], frame.player1Length) ||
		!read_int(parts[7], frame.player1Lives) ||
		!read_int(parts[8], frame.player2Score) ||
		!read_int(parts[9], frame.player2Length) ||
		!read_int(parts[10], frame.player2Lives) ||
		!read_int(parts[11], frame.foodCount) ||
		!read_int(parts[12], frame.resultCode))
	{
		return false;
	}

	if (parts[13].size() != ONLINE_MAP_CELLS)
	{
		return false;
	}

	frame.tick = tick;
	frame.gameOver = gameOver != 0;
	frame.mapData = parts[13];
	return true;
}

std::string build_online_map_data(const wall& game_wall)
{
	std::string mapData;
	mapData.reserve(ONLINE_MAP_CELLS);
	for (int y = 0; y < ONLINE_MAP_ROWS; ++y)
	{
		for (int x = 0; x < ONLINE_MAP_COLS; ++x)
		{
			mapData.push_back(game_wall.map[y][x]);
		}
	}
	return mapData;
}

bool apply_online_map_data(wall& game_wall, const std::string& mapData)
{
	if (mapData.size() != ONLINE_MAP_CELLS)
	{
		return false;
	}

	for (int y = 0; y < ONLINE_MAP_ROWS; ++y)
	{
		for (int x = 0; x < ONLINE_MAP_COLS; ++x)
		{
			game_wall.map[y][x] = mapData[y * ONLINE_MAP_COLS + x];
		}
	}
	return true;
}
