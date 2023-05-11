#ifndef MINI_MAP_H
#define MINI_MAP_H

#include <sstream>
#include <string>
#include "menu.h"
#include "subcoremap.h"
#include "Vector2D.h"

class MiniMap : public SDLMenu
{
public:
	MiniMap(SubCoreMap *subcoreMap);
	~MiniMap();

	int Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music);
	void Draw(SDL_Surface *screen);

	void SetTickPos(int x, int y);
	void Update(Vector2D player, double world_width, double world_height);
private:
	Sprite* mission;
	Sprite* map;
	
	std::stringstream value[8];
	SubCoreMap* pMap;
	Vector2D tickPos;
	Vector2D mapFactor;
	Vector2D percentFactor;
	
};

#endif