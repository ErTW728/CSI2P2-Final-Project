#include "Player.h"
#include <algorithm>

// fixed settings
namespace PlayerSetting {
	constexpr int init_HP = 100;
	constexpr int init_SAN = 100;
};

Player::Player() {
	reset();
}

void
Player::reset() {
	HP = PlayerSetting::init_HP;
	SAN = PlayerSetting::init_SAN;
	max_HP = PlayerSetting::init_HP;
	max_SAN = PlayerSetting::init_SAN;
	time_tokens = initial_time_tokens;
	past_exams = 0;
	san_invincible_counter = 0;
	exam_invincible_counter = 0;
	debuff_frame_counter = 0;
}

void
Player::take_damage(int damage) {
	if(damage <= 0 || exam_invincible_counter > 0) return;
	if(use_past_exam_for_damage()) return;
	HP = std::max(0, HP - damage);
}

void
Player::emotional_damage(int damage) {
	if(damage <= 0 || san_invincible_counter > 0 ||
		exam_invincible_counter > 0)
		return;
	if(use_past_exam_for_damage()) return;
	lose_san(calculate_san_damage(damage));
	san_invincible_counter = san_invincible_frames;
}

int
Player::get_san_damage_reduction_percent() const {
	if(max_HP <= 0) return 0;
	const int score = std::clamp(HP, 0, max_HP);
	return score * max_san_damage_reduction_percent / max_HP;
}

int
Player::calculate_san_damage(int base_damage) const {
	if(base_damage <= 0) return 0;
	const int remaining_percent =
		100 - get_san_damage_reduction_percent();
	// Round upward so a successful hit always deals at least 1 SAN damage.
	return std::max(1, (base_damage * remaining_percent + 99) / 100);
}

bool
Player::use_past_exam_for_damage() {
	if(past_exams <= 0) return false;
	--past_exams;
	exam_invincible_counter = exam_invincible_frames;
	return true;
}

void
Player::lose_san(int amount) {
	if(amount <= 0) return;
	SAN = std::max(0, SAN - amount);
}

void
Player::restore_san(int amount) {
	if(amount <= 0) return;
	SAN = std::min(max_SAN, SAN + amount);
}

void
Player::heal(int amount) {
	if(amount <= 0) return;
	HP = std::min(max_HP, HP + amount);
}

void
Player::add_time_tokens(int amount) {
	if(amount <= 0) return;
	time_tokens += amount;
}

bool
Player::can_purchase_san_recovery() const {
	return time_tokens >= san_recovery_cost && SAN < max_SAN;
}

bool
Player::can_purchase_past_exam() const {
	return time_tokens >= past_exam_cost &&
		past_exams < max_past_exams;
}

bool
Player::purchase_san_recovery() {
	if(!can_purchase_san_recovery()) return false;
	time_tokens -= san_recovery_cost;
	restore_san(san_recovery_amount);
	return true;
}

bool
Player::purchase_past_exam() {
	if(!can_purchase_past_exam()) return false;
	time_tokens -= past_exam_cost;
	++past_exams;
	return true;
}

void
Player::update() {
	if(san_invincible_counter > 0) --san_invincible_counter;
	if(exam_invincible_counter > 0) --exam_invincible_counter;
	++debuff_frame_counter;
	if(debuff_frame_counter >= 360000) debuff_frame_counter = 0;
}

bool
Player::controls_inverted() const {
	if(SAN >= 50) return false;
	if(SAN >= 25) {
		constexpr int cycle_frames = 8 * 60;
		constexpr int inverted_start = 6 * 60;
		return debuff_frame_counter % cycle_frames >= inverted_start;
	}
	constexpr int cycle_frames = 6 * 60;
	constexpr int inverted_start = 3 * 60;
	return SAN > 0 &&
		debuff_frame_counter % cycle_frames >= inverted_start;
}
