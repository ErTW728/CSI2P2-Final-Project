#include "LevelScript.h"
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

void
LevelScript::skip_to_end() {
	if(!active_) return;
	safety_frames_remaining_ = 0;
	elapsed_frames_ = duration_frames_;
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
	if(level < 1) return nullptr;
	return std::make_unique<CustomLevelScript>(
		LevelDesignConfig::generate_procedural_level(level));
}
