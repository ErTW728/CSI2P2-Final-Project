#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

class Player
{
public:
	static constexpr int initial_time_tokens = 3;
	static constexpr int level_clear_token_reward = 2;
	static constexpr int san_recovery_cost = 1;
	static constexpr int sanity_recovery_steps = 1;
	static constexpr int past_exam_cost = 2;
	static constexpr int game_clear_cost = 10;
	static constexpr int max_past_exams = 3;
	static constexpr int max_grade_index = 9;
	static constexpr int max_sanity_index = 5;

	Player();
	static void preload_damage_sounds();
	void reset();
	void update();
	void take_damage(int damage);
	void emotional_damage(int damage);
	void heal(int amount);
	void add_time_tokens(int amount);
	void spend_time_tokens(int amount);
	void restore_sanity(int amount = 1);
	void adjust_grade(int amount);
	void adjust_sanity(int amount);
	void set_past_exams(int amount);
	void restore_progress(
		int grade_index,
		int sanity_index,
		int time_tokens,
		int past_exams);
	bool can_purchase_san_recovery() const;
	bool can_purchase_past_exam() const;
	bool can_purchase_game_clear() const;
	bool purchase_san_recovery();
	bool purchase_past_exam();
	bool purchase_game_clear();
	void set_grade_locked(bool enabled) { grade_locked = enabled; }
	void set_sanity_locked(bool enabled) { sanity_locked = enabled; }
	void set_tokens_locked(bool enabled) { tokens_locked = enabled; }
	bool is_grade_locked() const { return grade_locked; }
	bool is_sanity_locked() const { return sanity_locked; }
	bool are_tokens_locked() const { return tokens_locked; }
	bool controls_inverted() const;
	bool sanity_noise_active() const {
		return noise_debuff_frames > 0;
	}
	const char *get_grade_label() const;
	int get_grade_index() const { return grade_index; }
	int get_max_grade_index() const { return max_grade_index; }
	bool has_failing_grade() const { return grade_index <= 0; }
	const char *get_sanity_emoji() const;
	const char *get_sanity_name() const;
	int get_sanity_index() const { return sanity_index; }
	int get_max_sanity_index() const { return max_sanity_index; }
	int get_time_tokens() const { return time_tokens; }
	int get_past_exams() const { return past_exams; }
	bool is_dead() const { return has_failing_grade(); }
	bool is_insane() const { return sanity_index <= 0; }
	bool is_damage_invincible() const {
		return damage_invincible_counter > 0 || exam_invincible_counter > 0;
	}
	bool is_exam_invincible() const { return exam_invincible_counter > 0; }
	int get_damage_invincible_counter() const {
		return damage_invincible_counter > exam_invincible_counter
			? damage_invincible_counter
			: exam_invincible_counter;
	}
private:
	void play_damage_sound(bool blocked_by_exam) const;
	bool use_past_exam_for_damage();
	void lower_grade();
	void improve_grade();
	void lower_sanity();
	void improve_sanity();

	int grade_index;
	int sanity_index;
	int time_tokens;
	int past_exams;
	int damage_invincible_counter;
	int exam_invincible_counter;
	int inverted_debuff_frames;
	int noise_debuff_frames;
	int debuff_roll_counter;
	bool grade_locked;
	bool sanity_locked;
	bool tokens_locked;
	static constexpr int damage_invincible_frames = 2 * 60;
	static constexpr int exam_invincible_frames = 3 * 60;
	static constexpr int debuff_duration_frames = 3 * 60;
	static constexpr int debuff_roll_interval_frames = 60;
};

#endif
