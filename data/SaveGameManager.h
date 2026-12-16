#ifndef SAVE_GAME_MANAGER_H_INCLUDED
#define SAVE_GAME_MANAGER_H_INCLUDED

#include <string>

struct SaveGameData {
	bool valid = false;
	int completed_level = -1;
	int grade_index = 9;
	int sanity_index = 5;
	int time_tokens = 3;
	int past_exams = 0;
};

class SaveGameManager
{
public:
	static constexpr int slot_count = 3;

	static SaveGameData load(int slot_index);
	static bool save(int slot_index, const SaveGameData &data);
	static bool erase(int slot_index);

private:
	static std::string slot_path(int slot_index);
};

#endif
