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
	int HP;
	int coin;
	int SAN;
private:
	int max_HP;
	int max_SAN;
	int coin_freq;
	int coin_increase;
	int coin_counter;
};

#endif
