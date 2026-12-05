#ifndef ANCIENT_MAGIC_ATTACK_H_INCLUDED
#define ANCIENT_MAGIC_ATTACK_H_INCLUDED

#include "../Object.h"
#include "../shapes/Point.h"

/**
 * @brief A flashing warning circle that becomes a persistent SAN hazard.
 */
class AncientMagicAttack : public Object
{
public:
	AncientMagicAttack(
		const Point &position,
		double radius,
		int san_damage,
		double warning_seconds = 3.0,
		double lifetime_seconds = 5.0,
		double damage_interval_seconds = 0.5);

	void update();
	void draw() override;
	bool hits(const Shape &target) const;
	bool is_active() const;
	bool is_finished() const;
	bool can_damage() const;
	void register_damage();

	int get_san_damage() const { return san_damage; }
	const Point &get_position() const { return position; }
	double get_radius() const { return radius; }

private:
	Point position;
	double radius;
	int san_damage;
	int elapsed_frames;
	int warning_frames;
	int lifetime_frames;
	int damage_interval_frames;
	int damage_cooldown_frames;
};

#endif
