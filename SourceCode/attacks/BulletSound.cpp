#include "BulletSound.h"
#include "../data/SoundCenter.h"
#include "../Utils.h"
#include <array>
#include <chrono>
#include <random>

namespace
{
	constexpr std::array<const char*, 4> sound_paths{{
		"./assets/sound/bullets/pop-2.mp3",
		"./assets/sound/bullets/pop-3.mp3",
		"./assets/sound/bullets/pop-6.mp3",
		"./assets/sound/bullets/pop-7.mp3"
	}};

	std::mt19937 &sound_random_engine() {
		static std::mt19937 engine(static_cast<unsigned int>(
			std::chrono::high_resolution_clock::now()
				.time_since_epoch().count()));
		return engine;
	}
}

void
BulletSound::preload() {
	SoundCenter *SC = SoundCenter::get_instance();
	for(const char *path : sound_paths)
		GAME_ASSERT(SC->preload(path), "cannot preload bullet sound: %s", path);
}

void
BulletSound::play_random() {
	std::uniform_int_distribution<size_t> distribution(
		0,
		sound_paths.size() - 1);
	SoundCenter::get_instance()->play(
		sound_paths[distribution(sound_random_engine())],
		ALLEGRO_PLAYMODE_ONCE);
}
