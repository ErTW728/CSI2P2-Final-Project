#ifndef LEVEL_SCRIPT_H_INCLUDED
#define LEVEL_SCRIPT_H_INCLUDED

#include <memory>

/**
 * @brief Common timeline interface for a level's unique events and attacks.
 */
class LevelScript
{
public:
	explicit LevelScript(double duration_seconds);
	virtual ~LevelScript() = default;

	void enter();
	void update();
	void draw();
	void exit();
	bool is_complete() const;
	void skip_to_end();
	int elapsed_seconds() const;
	int safety_seconds_remaining() const;

	static std::unique_ptr<LevelScript> create(int level);

protected:
	virtual void on_enter() {}
	virtual void on_update() {}
	virtual void on_draw() {}
	virtual void on_exit() {}

	bool at_second(double seconds) const;
	int elapsed_frames() const { return elapsed_frames_; }

private:
	double duration_seconds_;
	int duration_frames_;
	int elapsed_frames_;
	int safety_frames_remaining_;
	bool active_;
};

#endif
