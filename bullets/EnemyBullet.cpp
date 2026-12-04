#include "EnemyBullet.h"
#include "../data/DataCenter.h"
#include "../shapes/Circle.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>

EnemyBullet::EnemyBullet(
	const BulletSpec &spec,
	const Point &target
) : spec(spec), vx(0), vy(0) {
	const Point &start = spec.get_attack_position();
	shape.reset(new Circle{start.x, start.y, spec.get_radius()});

	switch(spec.get_attack_type()) {
		case EnemyAttackType::AIMED: {
			const double dx = target.x - start.x;
			const double dy = target.y - start.y;
			const double distance = std::sqrt(dx * dx + dy * dy);

			if(distance == 0) {
				vy = spec.get_speed();
			} else {
				vx = dx / distance * spec.get_speed();
				vy = dy / distance * spec.get_speed();
			}
			break;
		}
		case EnemyAttackType::STRAIGHT_DOWN: {
			vy = spec.get_speed();
			break;
		}
		case EnemyAttackType::DIRECTION: {
			vx = std::cos(spec.get_direction_radians()) * spec.get_speed();
			vy = std::sin(spec.get_direction_radians()) * spec.get_speed();
			break;
		}
	}
}

void
EnemyBullet::update() {
	DataCenter *DC = DataCenter::get_instance();
	shape->update_center_x(shape->center_x() + vx / DC->FPS);
	shape->update_center_y(shape->center_y() + vy / DC->FPS);
}

void
EnemyBullet::draw() {
	ALLEGRO_COLOR color;
	switch(spec.get_appearance()) {
		case EnemyBulletAppearance::RED_CIRCLE:
			color = al_map_rgb(255, 50, 50);
			break;
		case EnemyBulletAppearance::BLUE_CIRCLE:
			color = al_map_rgb(50, 120, 255);
			break;
	}

	al_draw_filled_circle(
		shape->center_x(),
		shape->center_y(),
		spec.get_radius(),
		color);
}

bool
EnemyBullet::is_outside() const {
	DataCenter *DC = DataCenter::get_instance();
	const double radius = spec.get_radius();
	return shape->center_x() < -radius ||
		shape->center_y() < -radius ||
		shape->center_x() > DC->game_field_length + radius ||
		shape->center_y() > DC->game_field_length + radius;
}
