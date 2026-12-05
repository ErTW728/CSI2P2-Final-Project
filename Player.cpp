#include "Player.h"
#include <algorithm>

// fixed settings
namespace PlayerSetting {
	constexpr int init_HP = 100;
	constexpr int init_SAN = 100;
};

Player::Player() : HP(PlayerSetting::init_HP), SAN(PlayerSetting::init_SAN) {
	max_HP = PlayerSetting::init_HP;
	max_SAN = PlayerSetting::init_SAN;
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
}
