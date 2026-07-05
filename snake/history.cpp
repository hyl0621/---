#include "history.h"

#include <fstream>

HistoryManager::HistoryManager(const std::string& file_name)
	: file_name(file_name)
{
	reload();
}

void HistoryManager::reload()
{
	records.clear();

	std::ifstream input(file_name);
	if (!input.is_open())
	{
		return;
	}

	std::string line;
	while (std::getline(input, line))
	{
		HistoryRecord record;
		if (parse_record(line, record))
		{
			records.push_back(record);
		}
	}
}

void HistoryManager::add_record(const std::string& version, const std::string& map_name, const std::string& username, int score)
{
	records.push_back({ version, map_name, username, score });
	save();
}

int HistoryManager::get_best_score(const std::string& version, const std::string& map_name, const std::string& username) const
{
	int best_score = 0;
	for (const HistoryRecord& record : records)
	{
		if (record.version == version && record.map_name == map_name && record.username == username && record.score > best_score)
		{
			best_score = record.score;
		}
	}
	return best_score;
}

std::vector<HistoryRecord> HistoryManager::get_records_by_username(const std::string& username) const
{
	std::vector<HistoryRecord> result;
	for (const HistoryRecord& record : records)
	{
		if (record.username == username)
		{
			result.push_back(record);
		}
	}
	return result;
}

bool HistoryManager::update_username(const std::string& old_username, const std::string& new_username)
{
	bool changed = false;
	for (HistoryRecord& record : records)
	{
		if (record.username == old_username)
		{
			record.username = new_username;
			changed = true;
		}
	}

	if (changed)
	{
		save();
	}
	return changed;
}

bool HistoryManager::delete_by_username(const std::string& username)
{
	bool changed = false;
	std::vector<HistoryRecord> kept_records;
	for (const HistoryRecord& record : records)
	{
		if (record.username == username)
		{
			changed = true;
		}
		else
		{
			kept_records.push_back(record);
		}
	}

	if (changed)
	{
		records = kept_records;
		save();
	}
	return changed;
}

const std::vector<HistoryRecord>& HistoryManager::get_records() const
{
	return records;
}

void HistoryManager::save() const
{
	std::ofstream output(file_name, std::ios::trunc);
	if (!output.is_open())
	{
		return;
	}

	for (const HistoryRecord& record : records)
	{
		output << record.version << '|' << record.map_name << '|' << record.username << '|' << record.score << '\n';
	}
}

bool HistoryManager::parse_record(const std::string& line, HistoryRecord& record)
{
	const size_t first_separator = line.find('|');
	if (first_separator == std::string::npos)
	{
		return false;
	}

	const size_t second_separator = line.find('|', first_separator + 1);
	if (second_separator == std::string::npos)
	{
		return false;
	}

	const size_t third_separator = line.find('|', second_separator + 1);

	try
	{
		record.version = line.substr(0, first_separator);
		if (third_separator == std::string::npos)
		{
			record.map_name = "";
			record.username = line.substr(first_separator + 1, second_separator - first_separator - 1);
			record.score = std::stoi(line.substr(second_separator + 1));
		}
		else
		{
			record.map_name = line.substr(first_separator + 1, second_separator - first_separator - 1);
			record.username = line.substr(second_separator + 1, third_separator - second_separator - 1);
			record.score = std::stoi(line.substr(third_separator + 1));
		}
	}
	catch (...)
	{
		return false;
	}

	return !record.version.empty() && !record.username.empty();
}
