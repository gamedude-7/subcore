
#include "MiniMap.h"

MiniMap::MiniMap(SubCoreMap *scMap)
{
	SDLMenu::SDLMenu();
	pMap = scMap;
	LoadBackground("Images/Menus/SC_ART_MScreen_Background.png");	

	if (pMap->getLevel() == LEVEL_1)			
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_DeepsVille_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_DeepsVille_Missions.png", 372, 185);
		mapFactor.x = 17;
		mapFactor.y = -33;
		percentFactor.x = 154;
		percentFactor.y = 173;
				
	}

	if (pMap->getLevel() == LEVEL_2)
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_ShadowReef_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_ShadowReef_Missions.png", 372, 185);
		mapFactor.x = -24;
		mapFactor.y = -21;
		percentFactor.x = 241;
		percentFactor.y = 161;
	}

	if (pMap->getLevel() == LEVEL_3)
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_Forest_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_Forest_Missions.png", 372, 185);
		mapFactor.x = -2;
		mapFactor.y = -28;
		percentFactor.x = 196;
		percentFactor.y = 174;
	}

	if (pMap->getLevel() == LEVEL_4)
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_DeepCave_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_DeepCave_Missions.png", 372, 185);
		mapFactor.x = 44;
		mapFactor.y = -19;
		percentFactor.x = 101;
		percentFactor.y = 155;
	}

	if (pMap->getLevel() == LEVEL_5)
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_ProcessingFacility_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_ProcessingFacility_Missions.png", 372, 185);
		mapFactor.x = -22;
		mapFactor.y = -33;
		percentFactor.x = 235;
		percentFactor.y = 176;
	}

	if (pMap->getLevel() == LEVEL_6)
	{
		map = new Sprite("Images/Menus/MScreenAssets/Maps/SC_ART_MapsMenu_CoreShaft_Map.png", 145, 407);
		mission = new Sprite("Images/Menus/MScreenAssets/Missions/SC_ART_MapsMenu_CoreShaft_Missions.png", 372, 185);
		mapFactor.x = 74;
		mapFactor.y = -2;
		percentFactor.x = 40;
		percentFactor.y = 118;
	}
		

}

void MiniMap::Draw(SDL_Surface *screen)
{

	//clear the screen before drawing
	SDL_FillRect(screen, 0, 0);

	if(underlay != NULL)
	{
		SDL_BlitSurface(underlay, &underlay->clip_rect, screen, &screen->clip_rect);
	}
	
	//154, 173
	background->Draw(screen);	
	mission->Draw(screen);
	map->Draw(screen);
	SDL_Rect rc_tick = {(Sint16)tickPos.x, (Sint16)tickPos.y, 5, 5 };
	SDL_FillRect(screen, &rc_tick, 0xFF0000);
	SDL_Flip(screen);
}

MiniMap::~MiniMap()
{
	if(mission != NULL)
	{
		delete mission;
		mission = NULL;
	}

	if(map != NULL)
	{
		delete map;
		map = NULL;
	}
}

void MiniMap::SetTickPos(int x, int y)
{
	tickPos.setX((double)x);
	tickPos.setY((double)y);
	return;
}

void MiniMap::Update( Vector2D player, double world_width, double world_height )
{
	double percentWidth = 0, percentHeight=0;
	percentWidth = player.x/world_width;
	double x = (map->getX() + mapFactor.x) + (percentWidth * percentFactor.x);
	double y = (map->getY() + mapFactor.y) + ((player.y/world_height) * percentFactor.y);
	
	SetTickPos((int)x ,(int)y );
}

int MiniMap::Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music)
{
	int ret =  -1;

	bool menudone = false;

	if(use_underlay == true)
	{
		underlay = SDL_ConvertSurface(screen, screen->format, SDL_SWSURFACE);
	}

	if(play_music == true)
	{
		if(LoadAudio() == 0)
		{
			music->Play();
		}
	}

	while(!menudone)
	{
		// get all mouse and keyboard input for the menu //
		SDL_Event Event;
		while(SDL_PollEvent(&Event) && !menudone)
		{
			switch(Event.type)
			{				
				case SDL_KEYUP:
				{
					switch(Event.key.keysym.sym)
					{					
						case SDLK_ESCAPE:
						case SDLK_m:
							if(allow_escape == true)
							{
								ret = -1;
								menudone = true;
							}
							break;
					}
					break;
				}
				case SDL_QUIT:
				{
					ret = EXIT_GAME;
					menudone = true;
					break;
				}
			}
		}		
	
		Draw(screen);
	}

	if(underlay != NULL)
	{
		SDL_FreeSurface(underlay);
	}

	if(play_music == true)
	{
		UnloadAudio();
	}

	return ret;	
}