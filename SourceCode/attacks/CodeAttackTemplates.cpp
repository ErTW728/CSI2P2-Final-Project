#include "CodeAttackTemplates.h"
#include "CodeLineAttack.h"
#include "../Utils.h"
#include <allegro5/allegro.h>
#include <array>
#include <cctype>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {
	struct TemplateDefinition
	{
		const char *code;
		double launch_interval;
		double bullet_speed;
		int damage;
		double horizontal_speed;
		double horizontal_range;
		double vertical_speed;
		double vertical_range;
	};

	constexpr size_t template_count =
		static_cast<size_t>(CodeAttackTemplate::TEMPLATE_COUNT);

	const std::array<TemplateDefinition, template_count> definitions{{
		{"std::cout<<\"DODGE\"<<std::endl;", 0.20, 145, 6, 50, 65, 18, 25},
		{"while(alive){dodge();}", 0.16, 165, 6, -60, 75, 32, 40},
		{"for(int i=0;i<10;i++){attack();}", 0.12, 190, 7, 72, 85, -38, 45},
		{"return survive();", 0.09, 220, 8, -90, 95, 45, 60},
		{"printf(\"Hello, World!\");", 0.18, 150, 6, 42, 70, 0, 0},
		{"scanf(\"%d\",&value);", 0.15, 175, 6, -48, 75, 24, 35},
		{"struct Player{int hp;};", 0.14, 170, 7, 65, 80, -26, 40},
		{"if(hit){dodge();}", 0.11, 195, 7, -78, 90, 34, 50},
		{"bullets.push_back(c);", 0.13, 185, 7, 58, 80, 42, 55},
		{"spawn_bullet(x,y);", 0.10, 205, 8, -85, 95, -32, 45},
		{"Hero* hero=&player;", 0.16, 165, 6, 46, 70, 28, 40},
		{"switch(state){case 1:run();}", 0.10, 200, 7, -70, 85, 38, 55},
		{"int pattern[4]={1,2,3,4};", 0.12, 188, 7, 68, 90, -44, 60},
		{"class Enemy{public:void fire();};", 0.09, 215, 8, -92, 100, 25, 45},
		{"auto fire=[&](){attack();};", 0.11, 198, 7, 76, 90, 48, 55},
		{"#include<iostream>", 0.17, 160, 6, -40, 65, -30, 40},
		{"using namespace std;", 0.15, 172, 6, 55, 75, 35, 45},
		{"do{move();}while(alive);", 0.11, 195, 7, -73, 90, -42, 55},
		{"try{survive();}catch(...){dodge();}", 0.08, 225, 8, 95, 105, 52, 65},
		{"enum class Phase{ONE,TWO};", 0.12, 185, 7, -66, 85, 33, 50},
		{"template<class T>void fire(T x);", 0.09, 212, 8, 88, 100, -46, 60},
		{"char* p=new char[8];", 0.14, 178, 7, -57, 80, 29, 45},
		{"if(danger)continue;", 0.10, 205, 8, 82, 95, -36, 50},
		{"int main(){return 0;}", 0.13, 190, 7, -64, 85, 40, 55}
	}};

	const ALLEGRO_COLOR keyword = al_map_rgb(78, 201, 176);
	const ALLEGRO_COLOR normal = al_map_rgb(220, 220, 220);
	const ALLEGRO_COLOR string_color = al_map_rgb(106, 182, 255);
	const ALLEGRO_COLOR number_color = al_map_rgb(181, 206, 168);
	const ALLEGRO_COLOR function_color = al_map_rgb(220, 220, 140);

	const std::unordered_set<std::string> keywords{
		"auto", "case", "catch", "char", "class", "continue", "do",
		"else", "enum", "for", "if", "include", "int", "namespace",
		"new", "public", "return", "struct", "switch", "template",
		"try", "using", "void", "while"
	};

	void append_characters(
		std::vector<CodeTokenSpec> &tokens,
		const std::string &text,
		ALLEGRO_COLOR color
	) {
		for(const char character : text)
			tokens.push_back(CodeTokenSpec{std::string(1, character), color});
	}

	std::vector<CodeTokenSpec> colorize(const std::string &code) {
		std::vector<CodeTokenSpec> tokens;
		for(size_t i = 0; i < code.size();) {
			if(code[i] == '"') {
				size_t end = i + 1;
				while(end < code.size()) {
					if(code[end] == '"' && code[end - 1] != '\\') {
						++end;
						break;
					}
					++end;
				}
				append_characters(tokens, code.substr(i, end - i), string_color);
				i = end;
				continue;
			}

			if(std::isdigit(static_cast<unsigned char>(code[i]))) {
				size_t end = i + 1;
				while(end < code.size() &&
					std::isdigit(static_cast<unsigned char>(code[end])))
					++end;
				append_characters(tokens, code.substr(i, end - i), number_color);
				i = end;
				continue;
			}

			if(std::isalpha(static_cast<unsigned char>(code[i])) ||
				code[i] == '_') {
				size_t end = i + 1;
				while(end < code.size() &&
					(std::isalnum(static_cast<unsigned char>(code[end])) ||
						code[end] == '_'))
					++end;
				const std::string word = code.substr(i, end - i);
				size_t next = end;
				while(next < code.size() && code[next] == ' ') ++next;
				const ALLEGRO_COLOR color = keywords.count(word)
					? keyword
					: (next < code.size() && code[next] == '('
						? function_color
						: normal);
				append_characters(tokens, word, color);
				i = end;
				continue;
			}

			append_characters(tokens, code.substr(i, 1), normal);
			++i;
		}
		return tokens;
	}
}

std::unique_ptr<CodeLineAttack>
CodeAttackTemplates::create(CodeAttackTemplate type) {
	const size_t index = static_cast<size_t>(type);
	GAME_ASSERT(index < definitions.size(), "Unknown code attack template.");
	const TemplateDefinition &definition = definitions[index];
	return std::make_unique<CodeLineAttack>(
		colorize(definition.code),
		100.0,
		0.35,
		definition.launch_interval,
		definition.bullet_speed,
		definition.damage,
		definition.horizontal_speed,
		300.0 - definition.horizontal_range,
		300.0 + definition.horizontal_range,
		definition.vertical_speed,
		100.0 - definition.vertical_range,
		100.0 + definition.vertical_range);
}

std::unique_ptr<CodeLineAttack>
CodeAttackTemplates::create(
	CodeAttackTemplate type,
	double spawn_x,
	double spawn_y
) {
	std::unique_ptr<CodeLineAttack> attack = create(type);
	attack->set_position(spawn_x, spawn_y, true);
	return attack;
}

std::vector<CodeAttackTemplate>
CodeAttackTemplates::all() {
	std::vector<CodeAttackTemplate> result;
	result.reserve(template_count);
	for(size_t i = 0; i < template_count; ++i)
		result.push_back(static_cast<CodeAttackTemplate>(i));
	return result;
}
