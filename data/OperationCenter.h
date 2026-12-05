#ifndef OPERATIONCENTER_H_INCLUDED
#define OPERATIONCENTER_H_INCLUDED

/**
 * @brief Class that defines functions for all object operations.
 * @details Object self-update, draw, and object-to-object interact functions are defined here.
 */
class OperationCenter
{
public:
	static OperationCenter *get_instance() {
		static OperationCenter OC;
		return &OC;
	}
	/**
	 * @brief Highest level update function.
	 * @details Calls all other update functions.
	 */
	void update();
	/**
	 * @brief Highest level draw function.
	 * @details Calls all other draw functions.
	 */
	void draw();
	~OperationCenter();
private:
	OperationCenter();
private:
	void _update_attackSource();
	void _update_flappyAttack();
	void _update_enemyBullet();
	void _update_textBullet();
	void _update_bouncingCatAttack();
	void _update_busAttack();
	void _update_ancientMagicAttack();
	void _update_imposterAttack();
private:
	void _draw_attackSource();
	void _draw_flappyAttack();
	void _draw_enemyBullet();
	void _draw_textBullet();
	void _draw_bouncingCatAttack();
	void _draw_busAttack();
	void _draw_ancientMagicAttack();
	void _draw_imposterAttack();
};

#endif
