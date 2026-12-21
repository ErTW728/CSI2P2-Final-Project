#include "SaveGameManager.h"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <fstream>

namespace {
	constexpr char save_header[] = "CSI2P2_SAVE_V1";
}

std::string
SaveGameManager::slot_path(int slot_index) {
	if(slot_index < 0 || slot_index >= slot_count) return "";
	return "./assets/data/save_slot_" +
		std::to_string(slot_index + 1) + ".txt";
}

SaveGameData
SaveGameManager::load(int slot_index) {
	SaveGameData data;
	const std::string path = slot_path(slot_index);
	if(path.empty()) return data;

	std::ifstream file(path);
	std::string header;
	if(!file || !(file >> header) || header != save_header) return data;

	bool has_level = false;
	bool has_grade = false;
	bool has_sanity = false;
	bool has_tokens = false;
	bool has_exams = false;
	std::string key;
	int value = 0;
	while(file >> key >> value) {
		if(key == "completed_level") {
			data.completed_level = value;
			has_level = true;
		} else if(key == "grade_index") {
			data.grade_index = value;
			has_grade = true;
		} else if(key == "sanity_index") {
			data.sanity_index = value;
			has_sanity = true;
		} else if(key == "time_tokens") {
			data.time_tokens = value;
			has_tokens = true;
		} else if(key == "past_exams") {
			data.past_exams = value;
			has_exams = true;
		}
	}

	data.valid = has_level && has_grade && has_sanity &&
		has_tokens && has_exams &&
		data.completed_level >= -1 &&
		data.grade_index >= 0 && data.grade_index <= 9 &&
		data.sanity_index >= 0 && data.sanity_index <= 5 &&
		data.time_tokens >= 0 &&
		data.past_exams >= 0 && data.past_exams <= 3;
	return data;
}

bool
SaveGameManager::save(int slot_index, const SaveGameData &data) {
	const std::string path = slot_path(slot_index);
	if(path.empty()) return false;

	std::ofstream file(path, std::ios::trunc);
	if(!file) return false;
	file << save_header << '\n'
		 << "completed_level " << std::max(-1, data.completed_level) << '\n'
		 << "grade_index " << std::clamp(data.grade_index, 0, 9) << '\n'
		 << "sanity_index " << std::clamp(data.sanity_index, 0, 5) << '\n'
		 << "time_tokens " << std::max(0, data.time_tokens) << '\n'
		 << "past_exams " << std::clamp(data.past_exams, 0, 3) << '\n';
	return static_cast<bool>(file);
}

bool
SaveGameManager::erase(int slot_index) {
	const std::string path = slot_path(slot_index);
	if(path.empty()) return false;
	errno = 0;
	return std::remove(path.c_str()) == 0 || errno == ENOENT;
}
