#ifndef ENEMYBULLET_H_INCLUDED
#define ENEMYBULLET_H_INCLUDED

#include "../Object.h"
#include "BulletSpec.h"
#include "../shapes/Point.h"

class EnemyBullet : public Object
{
public:
	EnemyBullet(const BulletSpec &spec, const Point &target);
	void update();
	void draw() override;
	bool is_outside() const;
	int get_damage() const { return spec.get_damage(); }
	const BulletSpec &get_spec() const { return spec; }

private:
	BulletSpec spec;
	double vx;
	double vy;
};

#endif
