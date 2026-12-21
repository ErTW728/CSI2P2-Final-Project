#ifndef SOUNDCENTER_H_INCLUDED
#define SOUNDCENTER_H_INCLUDED

#include <map>
#include <utility>
#include <string>
#include <vector>
#include <allegro5/allegro_audio.h>

/**
 * @brief Stores and manages audio samples and instances.
 * @details All data related to basic allegro audio (ALLEGRO_SAMPLE and ALLEGRO_SAMPLE_INSTANCE) are all managed by SoundCenter.
 * If any sample instance has finished playing, the sample instance will be destroyed via update function.
 */
class SoundCenter
{
public:
	static SoundCenter *get_instance() {
		static SoundCenter SC;
		return &SC;
	}
	~SoundCenter();
	bool init();
	void update();
	bool erase_sample(const std::string &path);
	bool preload(const std::string &path);
	ALLEGRO_SAMPLE_INSTANCE *play(const std::string &path, ALLEGRO_PLAYMODE mode);
	bool is_playing(const ALLEGRO_SAMPLE_INSTANCE *const inst);
	void toggle_playing(ALLEGRO_SAMPLE_INSTANCE *inst);
	void fade_in(
		ALLEGRO_SAMPLE_INSTANCE *inst,
		float target_gain,
		double duration_seconds);
	void fade_to(
		ALLEGRO_SAMPLE_INSTANCE *inst,
		float target_gain,
		double duration_seconds,
		bool stop_when_finished = false);
	void fade_out(
		ALLEGRO_SAMPLE_INSTANCE *inst,
		double duration_seconds,
		bool stop_when_finished = true);
	void set_master_volume(float volume);
	float get_master_volume() const { return master_volume; }
	void set_paused(bool paused);
private:
	SoundCenter();
	struct FadeState {
		ALLEGRO_SAMPLE_INSTANCE *instance;
		float start_gain;
		float target_gain;
		int total_frames;
		int elapsed_frames;
		bool stop_when_finished;
	};
	void remove_fade(ALLEGRO_SAMPLE_INSTANCE *inst);
	void update_fades();
	/**
	 * @brief This map container stores all audio data managed by SoundCenter.
	 * @details Key object of the map is audio path, and the respective value objects are ALLEGRO_SAMPLE* and a list of ALLEGRO_SAMPLE_INSTANCE*. The ALLEGRO_SAMPLE* represents the corresponding audio sample, and the list of ALLEGRO_SAMPLE_INSTANCE* represent all playing samples.
	 * Once the sample (ALLEGRO_SAMPLE*) is created, the sample will not be destroyed until the game process ends.
	 */
	std::map<std::string, std::pair<ALLEGRO_SAMPLE*, std::vector<ALLEGRO_SAMPLE_INSTANCE*>>> samples;
	/**
	 * @brief Sound update period.
	 */
	int update_period;
	float master_volume;
	std::vector<FadeState> fades;
};

#endif
