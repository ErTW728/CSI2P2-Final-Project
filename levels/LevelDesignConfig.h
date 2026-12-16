#ifndef LEVEL_DESIGN_CONFIG_H_INCLUDED
#define LEVEL_DESIGN_CONFIG_H_INCLUDED

#include <array>
#include <cstddef>
#include <string>
#include <vector>

enum class CustomAttackType {
	CODE,
	FLAPPY,
	FLOWER_BONUS,
	BONUS,
	SURROUND,
	BOUNCING_CAT,
	BUS,
	ANCIENT_MAGIC,
	IMPOSTER,
	SWEEP,
	COUNT
};

struct CustomAttackSetting {
	CustomAttackType type = CustomAttackType::CODE;
	bool enabled = false;
	double interval_seconds = 2.0;
	int amount = 1;
};

struct CustomLevelDefinition {
	CustomLevelDefinition();

	double duration_seconds = 30.0;
	int initial_past_exams = 0;
	std::array<CustomAttackSetting,
		static_cast<std::size_t>(CustomAttackType::COUNT)> attacks;
};

class LevelDesignConfig
{
public:
	static constexpr std::size_t built_in_level_count = 4;
	static LevelDesignConfig &instance();
	static const char *default_path();
	static const char *attack_name(CustomAttackType type);
	static CustomLevelDefinition generate_procedural_level(int level_number);

	bool load(const std::string &path = default_path());
	bool save(const std::string &path = default_path()) const;
	std::size_t level_count() const { return levels.size(); }
	std::size_t editable_level_count() const {
		return built_in_level_count + levels.size();
	}
	CustomLevelDefinition &level(std::size_t index) { return levels.at(index); }
	const CustomLevelDefinition &level(std::size_t index) const {
		return levels.at(index);
	}
	void add_level();
	void remove_level(std::size_t index);
	CustomLevelDefinition &editable_level(std::size_t index);
	const CustomLevelDefinition &editable_level(std::size_t index) const;
	bool has_built_in_override(int level_number) const;
	void mark_built_in_override(int level_number);
	void reset_built_in_level(int level_number);

private:
	LevelDesignConfig();
	void initialize_built_in_defaults();
	std::array<CustomLevelDefinition, built_in_level_count> built_in_levels;
	std::array<bool, built_in_level_count> built_in_overrides{};
	std::vector<CustomLevelDefinition> levels;
};

#endif
