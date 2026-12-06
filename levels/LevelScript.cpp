#include "LevelScript.h"
#include "Level1.h"
#include "Level2.h"
#include "Level3.h"
#include "Level4.h"
#include "CustomLevelScript.h"
#include "LevelDesignConfig.h"
#include "../data/DataCenter.h"
#include <cmath>

LevelScript::LevelScript(double duration_seconds) :
	duration_seconds_(duration_seconds),
	duration_frames_(0),
	elapsed_frames_(0),
	safety_frames_remaining_(0),
	active_(false)
{}

void
LevelScript::enter() {
	DataCenter *DC = DataCenter::get_instance();
	elapsed_frames_ = 0;
	duration_frames_ = static_cast<int>(
		std::round(duration_seconds_ * DC->FPS));
	safety_frames_remaining_ = static_cast<int>(
		std::round(3.0 * DC->FPS));
	active_ = true;
	on_enter();
}

void
LevelScript::update() {
	if(!active_) return;
	if(safety_frames_remaining_ > 0) {
		--safety_frames_remaining_;
		return;
	}
	++elapsed_frames_;
	on_update();
}

void
LevelScript::draw() {
	if(active_) on_draw();
}

void
LevelScript::exit() {
	if(!active_) return;
	on_exit();
	active_ = false;
}

bool
LevelScript::is_complete() const {
	return active_ && duration_frames_ > 0 &&
		elapsed_frames_ >= duration_frames_;
}

int
LevelScript::elapsed_seconds() const {
	return static_cast<int>(
		elapsed_frames_ / DataCenter::get_instance()->FPS);
}

int
LevelScript::safety_seconds_remaining() const {
	if(!active_ || safety_frames_remaining_ <= 0) return 0;
	return static_cast<int>(std::ceil(
		safety_frames_remaining_ /
		DataCenter::get_instance()->FPS));
}

bool
LevelScript::at_second(double seconds) const {
	const int target_frame = static_cast<int>(
		std::round(seconds * DataCenter::get_instance()->FPS));
	return elapsed_frames_ == target_frame;
}

std::unique_ptr<LevelScript>
LevelScript::create(int level) {
	const auto &config = LevelDesignConfig::instance();
	if(level >= 1 && level <= 4 &&
		config.has_built_in_override(level))
		return std::make_unique<CustomLevelScript>(
			config.editable_level(static_cast<std::size_t>(level - 1)));

	switch(level) {
		case 1: return std::make_unique<Level1>();
		case 2: return std::make_unique<Level2>();
		case 3: return std::make_unique<Level3>();
		case 4: return std::make_unique<Level4>();
		default: {
			const int custom_index = level - 5;
			if(custom_index < 0 ||
				static_cast<std::size_t>(custom_index) >= config.level_count())
				return nullptr;
			return std::make_unique<CustomLevelScript>(
				config.level(static_cast<std::size_t>(custom_index)));
		}
	}
}
