#include "Player.h"
#include <algorithm>

// fixed settings
namespace PlayerSetting {
	constexpr int init_HP = 100;
	constexpr int init_SAN = 100;
	constexpr int init_coin = 100;
	constexpr int coin_freq = 60;
	constexpr int coin_increase = 5;
};

Player::Player() : HP(PlayerSetting::init_HP), coin(PlayerSetting::init_coin) ,SAN(PlayerSetting::init_SAN) {
	max_HP = PlayerSetting::init_HP;
	max_SAN = PlayerSetting::init_SAN;
	this->coin_freq = PlayerSetting::coin_freq;
	this->coin_increase = PlayerSetting::coin_increase;
	coin_counter = PlayerSetting::coin_freq;
	san_invincible_counter = 0;
}

void
Player::take_damage(int damage) {
	if(damage <= 0) return;
	HP = std::max(0, HP - damage);
}

void
Player::emotional_damage(int damage) {
	if(damage <= 0 || san_invincible_counter > 0) return;
	SAN = std::max(0, SAN - damage);
	san_invincible_counter = san_invincible_frames;
}

void
Player::heal(int amount) {
	if(amount <= 0) return;
	HP = std::min(max_HP, HP + amount);
}

void
Player::update() {
	if(san_invincible_counter > 0) --san_invincible_counter;
	if(coin_counter) --coin_counter;
	else {
		coin += coin_increase;
		coin_counter = coin_freq;
	}
}
