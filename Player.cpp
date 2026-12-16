#include "Player.h"
#include "data/SoundCenter.h"
#include <algorithm>
#include <chrono>
#include <random>

namespace {
	constexpr char player_hit_sound_path[] =
		"./assets/sound/player/player-hit.ogg";
	constexpr char past_exam_block_sound_path[] =
		"./assets/sound/player/past-exam-block.ogg";
	constexpr float player_hit_sound_gain = 0.85f;
	constexpr float past_exam_block_sound_gain = 0.90f;
}

Player::Player() {
	reset();
}

void
Player::preload_damage_sounds() {
	SoundCenter *SC = SoundCenter::get_instance();
	SC->preload(player_hit_sound_path);
	SC->preload(past_exam_block_sound_path);
}

void
Player::reset() {
	grade_index = max_grade_index;
	sanity_index = max_sanity_index;
	time_tokens = initial_time_tokens;
	past_exams = 0;
	damage_invincible_counter = 0;
	exam_invincible_counter = 0;
	inverted_debuff_frames = 0;
	noise_debuff_frames = 0;
	debuff_roll_counter = 0;
	grade_locked = false;
	sanity_locked = false;
	tokens_locked = false;
}

void
Player::take_damage(int damage) {
	if(damage <= 0 || damage_invincible_counter > 0 ||
		exam_invincible_counter > 0)
		return;
	if(use_past_exam_for_damage()) {
		play_damage_sound(true);
		return;
	}
	play_damage_sound(false);
	lower_grade();
	lower_sanity();
	damage_invincible_counter = damage_invincible_frames;
}

void
Player::emotional_damage(int damage) {
	if(damage <= 0 || damage_invincible_counter > 0 ||
		exam_invincible_counter > 0)
		return;
	if(use_past_exam_for_damage()) {
		play_damage_sound(true);
		return;
	}
	play_damage_sound(false);
	lower_grade();
	lower_sanity();
	damage_invincible_counter = damage_invincible_frames;
}

void
Player::play_damage_sound(bool blocked_by_exam) const {
	ALLEGRO_SAMPLE_INSTANCE *instance =
		SoundCenter::get_instance()->play(
			blocked_by_exam
				? past_exam_block_sound_path
				: player_hit_sound_path,
			ALLEGRO_PLAYMODE_ONCE);
	if(instance)
		al_set_sample_instance_gain(
			instance,
			blocked_by_exam
				? past_exam_block_sound_gain
				: player_hit_sound_gain);
}

bool
Player::use_past_exam_for_damage() {
	if(past_exams <= 0) return false;
	--past_exams;
	exam_invincible_counter = exam_invincible_frames;
	return true;
}

void
Player::heal(int amount) {
	if(amount <= 0) return;
	improve_grade();
}

void
Player::lower_grade() {
	if(grade_locked) return;
	grade_index = std::max(0, grade_index - 1);
}

void
Player::improve_grade() {
	if(grade_locked) return;
	grade_index = std::min(max_grade_index, grade_index + 1);
}

void
Player::lower_sanity() {
	if(sanity_locked) return;
	sanity_index = std::max(0, sanity_index - 1);
}

void
Player::improve_sanity() {
	if(sanity_locked) return;
	sanity_index = std::min(max_sanity_index, sanity_index + 1);
	if(sanity_index >= 3) {
		inverted_debuff_frames = 0;
		noise_debuff_frames = 0;
		debuff_roll_counter = 0;
	}
}

const char *
Player::get_grade_label() const {
	static constexpr const char *labels[] = {
		"F", "C-", "C", "C+", "B-",
		"B", "B+", "A-", "A", "A+"};
	return labels[std::clamp(grade_index, 0, max_grade_index)];
}

const char *
Player::get_sanity_emoji() const {
	static constexpr const char *emojis[] = {
		u8"😵‍💫", u8"😖", u8"😞", u8"😑", u8"😊", u8"😆"};
	return emojis[std::clamp(sanity_index, 0, max_sanity_index)];
}

const char *
Player::get_sanity_name() const {
	static constexpr const char *names[] = {
		"DIZZY", "OVERWHELMED", "SAD", "NUMB", "CALM", "JOYFUL"};
	return names[std::clamp(sanity_index, 0, max_sanity_index)];
}

void
Player::add_time_tokens(int amount) {
	if(amount <= 0 || tokens_locked) return;
	time_tokens += amount;
}

void
Player::spend_time_tokens(int amount) {
	if(amount <= 0 || tokens_locked) return;
	time_tokens = std::max(0, time_tokens - amount);
}

void
Player::restore_sanity(int amount) {
	for(int i = 0; i < std::max(0, amount); ++i)
		improve_sanity();
}

void
Player::adjust_grade(int amount) {
	if(grade_locked || amount == 0) return;
	grade_index = std::clamp(
		grade_index + amount, 0, max_grade_index);
}

void
Player::adjust_sanity(int amount) {
	if(sanity_locked || amount == 0) return;
	sanity_index = std::clamp(
		sanity_index + amount, 0, max_sanity_index);
	if(sanity_index >= 3) {
		inverted_debuff_frames = 0;
		noise_debuff_frames = 0;
		debuff_roll_counter = 0;
	}
}

void
Player::set_past_exams(int amount) {
	past_exams = std::clamp(amount, 0, max_past_exams);
}

void
Player::restore_progress(
	int saved_grade_index,
	int saved_sanity_index,
	int saved_time_tokens,
	int saved_past_exams
) {
	grade_index = std::clamp(saved_grade_index, 0, max_grade_index);
	sanity_index = std::clamp(saved_sanity_index, 0, max_sanity_index);
	time_tokens = std::max(0, saved_time_tokens);
	past_exams = std::clamp(saved_past_exams, 0, max_past_exams);
	damage_invincible_counter = 0;
	exam_invincible_counter = 0;
	inverted_debuff_frames = 0;
	noise_debuff_frames = 0;
	debuff_roll_counter = 0;
}

bool
Player::can_purchase_san_recovery() const {
	return !sanity_locked && time_tokens >= san_recovery_cost &&
		sanity_index < max_sanity_index;
}

bool
Player::can_purchase_past_exam() const {
	return time_tokens >= past_exam_cost &&
		past_exams < max_past_exams;
}

bool
Player::can_purchase_game_clear() const {
	return time_tokens >= game_clear_cost;
}

bool
Player::purchase_san_recovery() {
	if(!can_purchase_san_recovery()) return false;
	if(!tokens_locked) time_tokens -= san_recovery_cost;
	for(int i = 0; i < sanity_recovery_steps; ++i)
		improve_sanity();
	return true;
}

bool
Player::purchase_past_exam() {
	if(!can_purchase_past_exam()) return false;
	if(!tokens_locked) time_tokens -= past_exam_cost;
	++past_exams;
	return true;
}

bool
Player::purchase_game_clear() {
	if(!can_purchase_game_clear()) return false;
	if(!tokens_locked) time_tokens -= game_clear_cost;
	return true;
}

void
Player::update() {
	if(damage_invincible_counter > 0) --damage_invincible_counter;
	if(exam_invincible_counter > 0) --exam_invincible_counter;
	if(inverted_debuff_frames > 0) --inverted_debuff_frames;
	if(noise_debuff_frames > 0) --noise_debuff_frames;

	if(sanity_index >= 3 || sanity_index <= 0) {
		inverted_debuff_frames = 0;
		noise_debuff_frames = 0;
		debuff_roll_counter = 0;
		return;
	}
	if(inverted_debuff_frames > 0 || noise_debuff_frames > 0) {
		debuff_roll_counter = 0;
		return;
	}
	if(++debuff_roll_counter < debuff_roll_interval_frames) return;
	debuff_roll_counter = 0;

	static std::mt19937 random_engine(static_cast<unsigned int>(
		std::chrono::high_resolution_clock::now()
			.time_since_epoch().count()));
	std::uniform_int_distribution<int> percent_distribution(1, 100);
	const int trigger_chance = sanity_index == 2 ? 25 : 45;
	if(percent_distribution(random_engine) > trigger_chance) return;

	std::uniform_int_distribution<int> effect_distribution(0, 1);
	if(effect_distribution(random_engine) == 0)
		inverted_debuff_frames = debuff_duration_frames;
	else
		noise_debuff_frames = debuff_duration_frames;
}

bool
Player::controls_inverted() const {
	return inverted_debuff_frames > 0;
}
