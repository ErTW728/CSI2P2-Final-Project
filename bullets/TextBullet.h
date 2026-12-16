#ifndef TEXT_BULLET_H_INCLUDED
#define TEXT_BULLET_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <random>
#include <string>

enum class TextBulletEffect
{
	DAMAGE_SAN,
	HEAL_HP
};

enum class TextBulletMovement
{
	LINEAR,
	BROWNIAN
};

class TextBullet : public Object
{
public:
	TextBullet(
		const std::string &text,
		const Point &start,
		const Point &target,
		double speed,
		int damage,
		ALLEGRO_FONT *font,
		ALLEGRO_COLOR color,
		TextBulletEffect effect = TextBulletEffect::DAMAGE_SAN,
		TextBulletMovement movement = TextBulletMovement::LINEAR);

	void update();
	void draw() override;
	bool is_outside() const;
	void set_expire_at_target(bool enabled) { expire_at_target = enabled; }
	int get_damage() const { return damage; }
	TextBulletEffect get_effect() const { return effect; }

private:
	std::string text;
	double vx;
	double vy;
	double maximum_speed;
	int damage;
	ALLEGRO_FONT *font;
	ALLEGRO_COLOR color;
	TextBulletEffect effect;
	TextBulletMovement movement;
	std::mt19937 random_engine;
	double visual_width;
	double visual_height;
	double remaining_target_distance;
	bool expire_at_target;
	bool target_reached;
};

#endif
