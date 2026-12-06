#include "LevelDesignConfig.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <utility>

namespace {
	constexpr std::size_t attack_count =
		static_cast<std::size_t>(CustomAttackType::COUNT);

	const char *attack_key(CustomAttackType type) {
		switch(type) {
			case CustomAttackType::CODE: return "CODE";
			case CustomAttackType::FLAPPY: return "FLAPPY";
			case CustomAttackType::FLOWER_BONUS: return "FLOWER_BONUS";
			case CustomAttackType::BOUNCING_CAT: return "BOUNCING_CAT";
			case CustomAttackType::BUS: return "BUS";
			case CustomAttackType::ANCIENT_MAGIC: return "ANCIENT_MAGIC";
			case CustomAttackType::IMPOSTER: return "IMPOSTER";
			case CustomAttackType::SWEEP: return "SWEEP";
			case CustomAttackType::COUNT: break;
		}
		return "UNKNOWN";
	}

	bool parse_attack_type(const std::string &key, CustomAttackType &type) {
		for(std::size_t i = 0; i < attack_count; ++i) {
			const auto candidate = static_cast<CustomAttackType>(i);
			if(key == attack_key(candidate)) {
				type = candidate;
				return true;
			}
		}
		return false;
	}
}

CustomLevelDefinition::CustomLevelDefinition() {
	for(std::size_t i = 0; i < attacks.size(); ++i) {
		attacks[i].type = static_cast<CustomAttackType>(i);
		attacks[i].enabled = false;
		attacks[i].interval_seconds = 2.0;
	}
}

LevelDesignConfig &
LevelDesignConfig::instance() {
	static LevelDesignConfig config;
	return config;
}

const char *
LevelDesignConfig::default_path() {
	return "./assets/data/custom_levels.txt";
}

const char *
LevelDesignConfig::attack_name(CustomAttackType type) {
	switch(type) {
		case CustomAttackType::CODE: return "CODE BULLETS";
		case CustomAttackType::FLAPPY: return "FLAPPY WALL";
		case CustomAttackType::FLOWER_BONUS: return "FLOWER / BONUS";
		case CustomAttackType::BOUNCING_CAT: return "BOUNCING CAT";
		case CustomAttackType::BUS: return "BUS";
		case CustomAttackType::ANCIENT_MAGIC: return "ANCIENT MAGIC";
		case CustomAttackType::IMPOSTER: return "IMPOSTER (ONCE)";
		case CustomAttackType::SWEEP: return "SWEEP";
		case CustomAttackType::COUNT: break;
	}
	return "UNKNOWN";
}

LevelDesignConfig::LevelDesignConfig() {
	initialize_built_in_defaults();
	load();
}

void
LevelDesignConfig::initialize_built_in_defaults() {
	built_in_overrides.fill(false);
	for(auto &definition : built_in_levels)
		definition = CustomLevelDefinition{};

	auto enable = [](CustomLevelDefinition &definition,
		CustomAttackType type, double interval) {
		auto &attack = definition.attacks[static_cast<std::size_t>(type)];
		attack.enabled = true;
		attack.interval_seconds = interval;
	};

	built_in_levels[0].duration_seconds = 30.0;
	enable(built_in_levels[0], CustomAttackType::CODE, 6.0);
	enable(built_in_levels[0], CustomAttackType::FLAPPY, 1.5);

	built_in_levels[1].duration_seconds = 40.0;
	enable(built_in_levels[1], CustomAttackType::CODE, 10.0);
	enable(built_in_levels[1], CustomAttackType::FLAPPY, 20.0);
	enable(built_in_levels[1], CustomAttackType::FLOWER_BONUS, 7.0);
	enable(built_in_levels[1], CustomAttackType::BOUNCING_CAT, 30.0);
	enable(built_in_levels[1], CustomAttackType::BUS, 14.0);
	enable(built_in_levels[1], CustomAttackType::ANCIENT_MAGIC, 16.0);
	enable(built_in_levels[1], CustomAttackType::IMPOSTER, 7.0);

	built_in_levels[2].duration_seconds = 50.0;
	enable(built_in_levels[2], CustomAttackType::CODE, 12.5);
	enable(built_in_levels[2], CustomAttackType::FLAPPY, 25.0);
	enable(built_in_levels[2], CustomAttackType::FLOWER_BONUS, 6.0);
	enable(built_in_levels[2], CustomAttackType::BOUNCING_CAT, 30.0);
	enable(built_in_levels[2], CustomAttackType::BUS, 12.0);
	enable(built_in_levels[2], CustomAttackType::ANCIENT_MAGIC, 14.0);
	enable(built_in_levels[2], CustomAttackType::IMPOSTER, 6.0);

	built_in_levels[3].duration_seconds = 60.0;
	enable(built_in_levels[3], CustomAttackType::CODE, 15.0);
	enable(built_in_levels[3], CustomAttackType::FLAPPY, 30.0);
	enable(built_in_levels[3], CustomAttackType::FLOWER_BONUS, 5.0);
	enable(built_in_levels[3], CustomAttackType::BOUNCING_CAT, 30.0);
	enable(built_in_levels[3], CustomAttackType::BUS, 10.0);
	enable(built_in_levels[3], CustomAttackType::ANCIENT_MAGIC, 12.0);
	enable(built_in_levels[3], CustomAttackType::IMPOSTER, 5.0);
	enable(built_in_levels[3], CustomAttackType::SWEEP, 9.0);
}

bool
LevelDesignConfig::load(const std::string &path) {
	initialize_built_in_defaults();
	levels.clear();
	std::ifstream input(path);
	if(!input) return false;

	std::vector<CustomLevelDefinition> loaded_levels;
	CustomLevelDefinition current;
	bool inside_level = false;
	int built_in_index = -1;
	auto commit_current = [&]() {
		if(!inside_level) return;
		if(built_in_index >= 0 &&
			built_in_index < static_cast<int>(built_in_level_count)) {
			built_in_levels[static_cast<std::size_t>(built_in_index)] = current;
			built_in_overrides[static_cast<std::size_t>(built_in_index)] = true;
		} else {
			loaded_levels.push_back(current);
		}
		inside_level = false;
		built_in_index = -1;
	};
	std::string token;
	while(input >> token) {
		if(token.empty()) continue;
		if(token[0] == '#') {
			std::string ignored;
			std::getline(input, ignored);
			continue;
		}
		if(token == "LEVEL_DESIGN_CONFIG") {
			int version = 0;
			input >> version;
			continue;
		}
		if(token == "LEVEL") {
			commit_current();
			current = CustomLevelDefinition{};
			input >> current.duration_seconds;
			current.duration_seconds = std::clamp(
				current.duration_seconds, 10.0, 180.0);
			inside_level = true;
			built_in_index = -1;
			continue;
		}
		if(token == "BUILTIN") {
			commit_current();
			int level_number = 0;
			current = CustomLevelDefinition{};
			input >> level_number >> current.duration_seconds;
			current.duration_seconds = std::clamp(
				current.duration_seconds, 10.0, 180.0);
			built_in_index = level_number - 1;
			inside_level = built_in_index >= 0 &&
				built_in_index < static_cast<int>(built_in_level_count);
			continue;
		}
		if(token == "ATTACK" && inside_level) {
			std::string type_key;
			int enabled = 0;
			double interval = 2.0;
			input >> type_key >> enabled >> interval;
			CustomAttackType type;
			if(parse_attack_type(type_key, type)) {
				auto &setting = current.attacks[
					static_cast<std::size_t>(type)];
				setting.enabled = enabled != 0;
				setting.interval_seconds = std::clamp(interval, 0.3, 30.0);
			}
			continue;
		}
		if(token == "END" && inside_level) {
			commit_current();
		}
	}
	commit_current();
	levels = std::move(loaded_levels);
	return true;
}

bool
LevelDesignConfig::save(const std::string &path) const {
	std::ofstream output(path, std::ios::trunc);
	if(!output) return false;

	output << "LEVEL_DESIGN_CONFIG 1\n";
	output << "# BUILTIN entries override levels 1-4; LEVEL entries start at level 5.\n";
	output << std::fixed << std::setprecision(2);
	auto write_definition = [&](const char *header,
		int number, const CustomLevelDefinition &definition) {
		output << header;
		if(number > 0) output << ' ' << number;
		output << ' ' << definition.duration_seconds << "\n";
		for(const auto &attack : definition.attacks) {
			output << "ATTACK " << attack_key(attack.type) << ' '
				<< (attack.enabled ? 1 : 0) << ' '
				<< attack.interval_seconds << "\n";
		}
		output << "END\n";
	};
	for(std::size_t i = 0; i < built_in_level_count; ++i) {
		if(built_in_overrides[i])
			write_definition("BUILTIN", static_cast<int>(i + 1), built_in_levels[i]);
	}
	for(const auto &definition : levels) {
		write_definition("LEVEL", 0, definition);
	}
	return static_cast<bool>(output);
}

void
LevelDesignConfig::add_level() {
	levels.emplace_back();
}

void
LevelDesignConfig::remove_level(std::size_t index) {
	if(index >= levels.size()) return;
	levels.erase(levels.begin() + index);
}

CustomLevelDefinition &
LevelDesignConfig::editable_level(std::size_t index) {
	if(index < built_in_level_count) return built_in_levels.at(index);
	return levels.at(index - built_in_level_count);
}

const CustomLevelDefinition &
LevelDesignConfig::editable_level(std::size_t index) const {
	if(index < built_in_level_count) return built_in_levels.at(index);
	return levels.at(index - built_in_level_count);
}

bool
LevelDesignConfig::has_built_in_override(int level_number) const {
	if(level_number < 1 ||
		level_number > static_cast<int>(built_in_level_count)) return false;
	return built_in_overrides[static_cast<std::size_t>(level_number - 1)];
}

void
LevelDesignConfig::mark_built_in_override(int level_number) {
	if(level_number < 1 ||
		level_number > static_cast<int>(built_in_level_count)) return;
	built_in_overrides[static_cast<std::size_t>(level_number - 1)] = true;
}

void
LevelDesignConfig::reset_built_in_level(int level_number) {
	if(level_number < 1 ||
		level_number > static_cast<int>(built_in_level_count)) return;
	const std::size_t index = static_cast<std::size_t>(level_number - 1);
	const auto saved_definitions = built_in_levels;
	const auto saved_overrides = built_in_overrides;
	initialize_built_in_defaults();
	const CustomLevelDefinition default_definition = built_in_levels[index];
	built_in_levels = saved_definitions;
	built_in_levels[index] = default_definition;
	built_in_overrides = saved_overrides;
	built_in_overrides[index] = false;
}
