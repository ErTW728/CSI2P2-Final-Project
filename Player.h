#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

class Player
{
public:
	Player();
	void update();
	void take_damage(int damage);
	void emotional_damage(int damage);
	void heal(int amount);
	int get_max_HP() const { return max_HP; }
	int get_max_SAN() const { return max_SAN; }
	bool is_dead() const { return HP <= 0; }
	bool is_insane() const { return SAN <= 0; }
	bool is_san_invincible() const { return san_invincible_counter > 0; }
	int get_san_invincible_counter() const { return san_invincible_counter; }
	int HP;
	int coin;
	int SAN;
private:
	int max_HP;
	int max_SAN;
	int coin_freq;
	int coin_increase;
	int coin_counter;
	int san_invincible_counter;
	static constexpr int san_invincible_frames = 30;
};

#endif
