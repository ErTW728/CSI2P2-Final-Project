#ifndef BOUNCING_CAT_ATTACK_H_INCLUDED
#define BOUNCING_CAT_ATTACK_H_INCLUDED

#include "../Object.h"
#include "../algif5/algif.h"
#include "../shapes/Point.h"
#include <string>

/**
 * @brief Animated cat hazard that rotates and bounces off the playfield edges.
 */
class BouncingCatAttack : public Object
{
public:
	static constexpr const char *default_image_path =
		"./assets/image/hazards/spinning-cat-transparent.gif";

	BouncingCatAttack(
		const std::string &gif_path,
		double size,
		double speed,
		double angular_speed_degrees,
		int damage,
		int damage_cooldown_frames = 60);

	void update(double fps, double field_width, double field_height);
	void draw() override;
	bool hits(const Shape &target) const;
	bool can_damage() const { return damage_counter == 0; }
	void register_damage();

	int get_damage() const { return damage; }
	const Point &get_position() const { return position; }
	const Point &get_velocity() const { return velocity; }
	double get_angle_degrees() const;

private:
	void rebuild_hitbox();

	ALGIF_ANIMATION *animation;
	Point position;
	Point velocity;
	double size;
	double angle_radians;
	double angular_speed_radians;
	int damage;
	int damage_cooldown_frames;
	int damage_counter;
};

#endif
