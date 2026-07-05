#pragma once

#include <string>
#include <vector>

struct HistoryRecord
{
	std::string version;
	std::string map_name;
	std::string username;
	int score;
};

class HistoryManager
{
public:
	explicit HistoryManager(const std::string& file_name = "history.txt");

	void reload();
	void add_record(const std::string& version, const std::string& map_name, const std::string& username, int score);
	int get_best_score(const std::string& version, const std::string& map_name, const std::string& username) const;
	std::vector<HistoryRecord> get_records_by_username(const std::string& username) const;
	bool update_username(const std::string& old_username, const std::string& new_username);
	bool delete_by_username(const std::string& username);
	const std::vector<HistoryRecord>& get_records() const;

private:
	std::string file_name;
	std::vector<HistoryRecord> records;

	void save() const;
	static bool parse_record(const std::string& line, HistoryRecord& record);
};
