#include "subcoreminimap.h"

SubCoreMiniMap::SubCoreMiniMap()
{
	background = NULL;
	map = NULL;
	cover = NULL;
	tickPos = Vector2D(0, 0);
}

SubCoreMiniMap::SubCoreMiniMap(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover)
{
	background = NULL;
	map = NULL;
	cover = NULL;
	tickPos = Vector2D(0, 0);

	Initialize(x, y, fn_background, fn_map, fn_cover);
}

SubCoreMiniMap::~SubCoreMiniMap()
{
	Destroy();
}

// draw the minimap to the screen
void SubCoreMiniMap::Draw(SDL_Surface *screen)
{
	if(background && map && cover)
	{
		background->Draw(screen);
		map->Draw(screen);
		cover->Draw(screen);

		SDL_Rect rc_tick = {(Sint16)tickPos.x, (Sint16)tickPos.y, 5, 5 };
		SDL_FillRect(screen, &rc_tick, 0xFF0000);
	}
	
	return;
}
	
// set the screen position of the minimap
void SubCoreMiniMap::SetMiniMapPos(int x, int y)
{
	if(background && map && cover)
	{
		background->setPosition(x, y);
		int map_x = x + (background->getTileWidth() / 2) - (map->getTileWidth() / 2);
		int map_y = y + (background->getTileHeight() / 2) - (map->getTileHeight() / 2);
		map->setPosition(map_x, map_y);
		cover->setPosition(x, y);
	}

	return;
}

// set the position of the tick representing player's position
void SubCoreMiniMap::SetTickPos(int x, int y)
{
	tickPos.setX((double)x);
	tickPos.setY((double)y);

	return;
}

// make the minimap visible on screen
void SubCoreMiniMap::Show()
{
	if(background && map && cover)
	{
		background->visible = 1;
		map->visible = 1;
		cover->visible = 1;
	}
	return;
}

// hide the minimap
void SubCoreMiniMap::Hide()
{
	background->visible = 0;
	map->visible = 0;
	cover->visible = 0;

	return;
}
	
// check if the minimap is visible
bool SubCoreMiniMap::isVisible()
{
	return (bool)(map->visible != 0);
}
	
// load all the minimap art and set it's initial screen position
int SubCoreMiniMap::Initialize(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover)
{
	int retval = 0;

	background = new Sprite();
	map = new Sprite();
	cover = new Sprite();

	if (background->Init(fn_background, 0, 0) != 0)
	{
		fprintf(stderr, "Failed to load minimap background!\n");
		retval = -1;
	}

	if (retval == 0)
	{
		if (map->Init(fn_map, 0, 0) != 0)
		{
			fprintf(stderr, "Failed to load minimap image!\n");
			retval = -1;
		}
	}

	if (retval == 0)
	{
		if (cover->Init(fn_cover, 0, 0) != 0)
		{
			fprintf(stderr, "Failed to load minimap cover!\n");
			retval = -1;
		}
	}

	SetMiniMapPos(x, y);
	
	if(retval != 0)
	{
		Destroy();
	}

	return retval;
}

// do cleanup for the minimap
void SubCoreMiniMap::Destroy()
{
	if(background != NULL)
	{
		delete background;
		background = NULL;
	}
	
	if(map != NULL)
	{
		delete map;
		map = NULL;
	}

	if(cover != NULL)
	{
		delete cover;
		cover = NULL;
	}

	tickPos = Vector2D(0, 0);

}