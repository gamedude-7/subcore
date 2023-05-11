/*
Author: Ben Pesowsky, 77253, benjamin.pesowsky@rcc.yorkvilleu.ca
Created: January 9, 2011
Updated: January 10, 2011

Title: Sub Core Mini Map Class Declaration
Description: Defines a class for managing minimaps separately from the SubCoreMap class
Discussion: N/A
*/

#ifndef INC_MINIMAP_H
#define INC_MINIMAP_H

#include "Definitions.h"
#include "Vector2D.h"
#include "Sprite.h"

class SubCoreMiniMap
{
friend class SubCoreHUD;
public:

	SubCoreMiniMap();
	SubCoreMiniMap(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover);
	~SubCoreMiniMap();

	// draw the minimap to the screen
	void Draw(SDL_Surface *screen);
	
	// set the screen position of the minimap
	void SetMiniMapPos(int x, int y);

	// set the position of the tick representing player's position
	void SetTickPos(int x, int y);

	// make the minimap visible on screen
	void Show();

	// hide the minimap
	void Hide();
	
	// check if the minimap is visible
	bool isVisible();
	
	// load all the minimap art and set it's initial screen position
	int Initialize(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover);

	// do cleanup for the minimap
	void Destroy();

private:
	// the position of the tick that represents the player
	Vector2D tickPos;

	// the brown paper texture that goes behind the map
	Sprite *background;

	// the minimap itself
	// this is a separate image so that it can be proportional with the full size map
	// this should be centered between the background and cover layers
	Sprite *map;

	// the glass porthole cover that goes over the map
	// 32bit PNG with alpha channel, use -1 for sprite alpha argument to signify PNG with alpha
	Sprite *cover;

};

#endif