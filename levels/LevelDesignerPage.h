#ifndef LEVEL_DESIGNER_PAGE_H_INCLUDED
#define LEVEL_DESIGNER_PAGE_H_INCLUDED

#include "LevelDesignConfig.h"
#include <cstddef>
#include <memory>
#include <string>

class Button;

class LevelDesignerPage
{
public:
	LevelDesignerPage();
	~LevelDesignerPage();

	/** @return true when the page should return to the start screen. */
	bool update();
	void draw() const;
	bool consume_play_request(CustomLevelDefinition &definition);

private:
	CustomLevelDefinition *current_level();
	const CustomLevelDefinition *current_level() const;
	CustomAttackSetting *current_attack();
	const CustomAttackSetting *current_attack() const;
	void mark_changed();
	bool save();
	void update_enabled_states();

	std::unique_ptr<Button> back_button;
	std::unique_ptr<Button> save_button;
	std::unique_ptr<Button> add_level_button;
	std::unique_ptr<Button> delete_level_button;
	std::unique_ptr<Button> previous_level_button;
	std::unique_ptr<Button> next_level_button;
	std::unique_ptr<Button> duration_down_button;
	std::unique_ptr<Button> duration_up_button;
	std::unique_ptr<Button> previous_attack_button;
	std::unique_ptr<Button> next_attack_button;
	std::unique_ptr<Button> toggle_attack_button;
	std::unique_ptr<Button> more_often_button;
	std::unique_ptr<Button> less_often_button;
	std::unique_ptr<Button> amount_up_button;
	std::unique_ptr<Button> amount_down_button;
	std::unique_ptr<Button> exam_up_button;
	std::unique_ptr<Button> exam_down_button;
	std::size_t selected_level;
	std::size_t selected_attack;
	bool dirty;
	bool play_requested;
	std::string status_message;
};

#endif
