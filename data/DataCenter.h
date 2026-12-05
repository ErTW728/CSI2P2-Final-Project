#ifndef DATACENTER_H_INCLUDED
#define DATACENTER_H_INCLUDED

#include <map>
#include <vector>
#include <allegro5/keycodes.h>
#include <allegro5/mouse.h>
#include "../shapes/Point.h"

class Player;
class Level;
class Hero;
class EnemyBullet;
class AttackSource;
class FlappyAttack;
class TextBullet;
class BouncingCatAttack;
class BusAttack;
class AncientMagicAttack;
class ImposterAttack;

/**
 * @brief Stores generic global data and relatively small data structures.
 * @details The globally used data such as FPS (frames per second), windows size, game region, and states of input devices (mouse and keyboard).
 * Player and Level are stored here mainly because the objects are small enough that do not require complex management.
 * Other specific data like game objects (towers, monsters ... etc) or ALLEGRO_BITMAP will be managed by other center objects.
 */
class DataCenter
{
public:
	static DataCenter *get_instance() {
		static DataCenter DC;
		return &DC;
	}
	~DataCenter();
public:
	double FPS;
	int window_width, window_height;
	/** @brief Size of the playable area. */
	int game_field_width, game_field_height;
	/**
	 * @brief Stores the keyboard state whether a key is being pressed.
	 * @details The states will be updated once a key is pressed, asynchronously with frame update.
	 * @see Game::execute()
	 */
	bool key_state[ALLEGRO_KEY_MAX];
	/**
	 * @brief Stores the keyboard states of the previous frame.
	 * @details The states will be updated every frame.
	 * @see Game::game_update()
	 */
	bool prev_key_state[ALLEGRO_KEY_MAX];
	/**
	 * @brief Stores the mouse position relative to the game window.
	 * @details The state will be update once the mouse is moved.
	 * @see Game::execute()
	 */
	Point mouse;
	/**
	 * @brief Stores the state of every mouse button.
	 * @details The state will be update once a mouse button is clicked.
	 * @see Game::execute()
	 */
	bool mouse_state[ALLEGRO_MOUSE_MAX_EXTRA_AXES];
	/** @brief Latches mouse-button down events until the next game update. */
	bool mouse_pressed[ALLEGRO_MOUSE_MAX_EXTRA_AXES];
	/**
	 * @brief Stores the state of every mouse button of the previous frame.
	 * @details The state will be update every frame.
	 * @see Game::game_update()
	 */
	bool prev_mouse_state[ALLEGRO_MOUSE_MAX_EXTRA_AXES];
public:
	/** @brief Stores the player's HP and SAN state. */
	Player *player;
	/**
	 * @brief Loads and stores the information of a level.
	 * @see Level
	 */
	Level *level;
	std::vector<EnemyBullet*> enemyBullets;
	std::vector<AttackSource*> attackSources;
	std::vector<FlappyAttack*> flappyAttacks;
	std::vector<TextBullet*> textBullets;
	std::vector<BouncingCatAttack*> catAttacks;
	std::vector<BusAttack*> busAttacks;
	std::vector<AncientMagicAttack*> ancientMagicAttacks;
	std::vector<ImposterAttack*> imposterAttacks;
	Hero *hero;
private:
	DataCenter();
};

#endif
