#ifndef FONTCENTER_H_INCLUDED
#define FONTCENTER_H_INCLUDED

#include <array>
#include <map>
#include <string>
#include <utility>
#include <allegro5/allegro_font.h>

// fixed settings
namespace FontSize
{
	static constexpr int TINY = 10, SMALL = 12, MEDIUM = 24, LARGE = 36;
	static constexpr std::array<int, 4> list({
		FontSize::TINY, FontSize::SMALL,
		FontSize::MEDIUM, FontSize::LARGE
	});
};

/**
 * @brief Stores and manages fonts.
 * @details While FontCenter is initializing, it will use the fixed settings to create ALLEGRO_FONT* instances and store them. The created font instances will be stored in map and use font size as the key.
 */
class FontCenter
{
public:
	static FontCenter *get_instance() {
		static FontCenter FC;
		return &FC;
	}
	~FontCenter();
	void init();
	ALLEGRO_FONT *get_scaled_font(ALLEGRO_FONT *base_font, double scale);
public:
	std::map<int, ALLEGRO_FONT*> caviar_dreams;
	std::map<int, ALLEGRO_FONT*> courier_new;
	std::map<int, ALLEGRO_FONT*> cascadia_mono;
	std::map<int, ALLEGRO_FONT*> chinese;
	std::map<int, ALLEGRO_FONT*> chinese_bold;
	std::map<int, ALLEGRO_FONT*> emoji;
private:
	FontCenter() {}
	std::map<ALLEGRO_FONT*, std::pair<std::string, int>> font_sources;
	std::map<std::pair<std::string, int>, ALLEGRO_FONT*> scaled_fonts;
};

#endif
