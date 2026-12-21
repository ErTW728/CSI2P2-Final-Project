#ifndef HERO_H_INCLUDED
#define HERO_H_INCLUDED

#include "Object.h"
#include <array>
#include <cstddef>
#include <allegro5/bitmap.h>

enum class HeroState {
	NORMAL,
	BROKEN,
	HERO_STATE_MAX
};

class Hero : public Object
{
public:
	void init();
	void update();
	void draw() override;
	void draw_without_damage_flash();
	void set_state(HeroState next_state) { state = next_state; }
	void set_movement_bounds(double left, double top, double right, double bottom);
	void reset_movement_bounds();

private:
	static constexpr int step = 5;
	static constexpr int sprite_size = 10;
	static constexpr int hitbox_size = 10;
	HeroState state = HeroState::NORMAL;
	std::array<ALLEGRO_BITMAP*, static_cast<std::size_t>(HeroState::HERO_STATE_MAX)> images{};
	double movement_left = 0.0;
	double movement_top = 0.0;
	double movement_right = 0.0;
	double movement_bottom = 0.0;
};

#endif
