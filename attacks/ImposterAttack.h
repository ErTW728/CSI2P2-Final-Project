#ifndef IMPOSTER_ATTACK_H_INCLUDED
#define IMPOSTER_ATTACK_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"
#include <allegro5/bitmap.h>
#include <string>

/** @brief A persistent chaser with a limited homing turn rate. */
class ImposterAttack : public Object
{
public:
	static constexpr const char *default_image_path =
		"./assets/image/hazards/imposter.png";

	ImposterAttack(
		const std::string &image_path,
		double width,
		double height,
		double speed,
		double turn_rate_degrees,
		int damage,
		int damage_cooldown_frames = 90);

	void update(
		double fps,
		const Point &target,
		double field_width,
		double field_height);
	void draw() override;
	bool hits(const Shape &target) const;
	bool can_damage() const { return damage_counter == 0; }
	void register_damage();

	int get_damage() const { return damage; }
	const Point &get_position() const { return position; }
	const Point &get_velocity() const { return velocity; }

private:
	void rebuild_hitbox();

	ALLEGRO_BITMAP *image;
	Point position;
	Point velocity;
	double width;
	double height;
	double speed;
	double turn_rate_radians;
	int damage;
	int damage_cooldown_frames;
	int damage_counter;
};

#endif
