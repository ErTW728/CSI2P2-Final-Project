#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

class Player
{
public:
	static constexpr int initial_time_tokens = 3;
	static constexpr int level_clear_token_reward = 2;
	static constexpr int san_recovery_cost = 1;
	static constexpr int san_recovery_amount = 20;
	static constexpr int past_exam_cost = 2;
	static constexpr int max_past_exams = 3;
	static constexpr int winning_score = 60;
	static constexpr int max_san_damage_reduction_percent = 50;

	Player();
	void reset();
	void update();
	void take_damage(int damage);
	void emotional_damage(int damage);
	void lose_san(int amount);
	void restore_san(int amount);
	void heal(int amount);
	void add_time_tokens(int amount);
	bool can_purchase_san_recovery() const;
	bool can_purchase_past_exam() const;
	bool purchase_san_recovery();
	bool purchase_past_exam();
	bool controls_inverted() const;
	int get_max_HP() const { return max_HP; }
	int get_max_SAN() const { return max_SAN; }
	int get_san_damage_reduction_percent() const;
	int get_time_tokens() const { return time_tokens; }
	int get_past_exams() const { return past_exams; }
	bool is_dead() const { return HP <= 0; }
	bool is_insane() const { return SAN <= 0; }
	bool is_san_invincible() const {
		return san_invincible_counter > 0 || exam_invincible_counter > 0;
	}
	bool is_exam_invincible() const { return exam_invincible_counter > 0; }
	int get_san_invincible_counter() const {
		return san_invincible_counter > exam_invincible_counter
			? san_invincible_counter
			: exam_invincible_counter;
	}
	int get_debuff_frame_counter() const { return debuff_frame_counter; }
	int HP;
	int SAN;
private:
	bool use_past_exam_for_damage();
	int calculate_san_damage(int base_damage) const;

	int max_HP;
	int max_SAN;
	int time_tokens;
	int past_exams;
	int san_invincible_counter;
	int exam_invincible_counter;
	int debuff_frame_counter;
	static constexpr int san_invincible_frames = 30;
	static constexpr int exam_invincible_frames = 3 * 60;
};

#endif
