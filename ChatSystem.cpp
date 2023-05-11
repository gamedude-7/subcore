
#include "ChatSystem.h"

ChatSystem::ChatSystem( SubCoreMap *scMap)
{
	SDLMenu::SDLMenu();
	pMap = scMap ;
	currentChatPanel = 0;
		
	if (scMap->getLevel() == LEVEL_1)			
	{
		numOfPanels = 14;
		for (int i = 0; i < numOfPanels; i++ )
		{
			value[i] << "Images/mission1/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}
	else if (scMap->getLevel() == LEVEL_2)			
	{
		numOfPanels = 4;
		for (int i = 0; i < numOfPanels; i++ )
		{
			value[i] << "Images/mission2/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}
	else if (scMap->getLevel() == LEVEL_3)
	{
		numOfPanels = 5;
		for (int i = 0; i < 5; i++ )
		{
			value[i] << "Images/mission3/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}
	else if (scMap->getLevel() == LEVEL_4)
	{
		numOfPanels = 4;
		for (int i = 0; i < numOfPanels; i++ )
		{
			value[i] << "Images/mission4/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}
	else if (scMap->getLevel() == LEVEL_5)
	{
		numOfPanels = 2;
		for (int i = 0; i < numOfPanels; i++ )
		{
			value[i] << "Images/mission5/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}
	else if (scMap->getLevel() == LEVEL_6)
	{
		numOfPanels = 7;
		for (int i = 0; i < numOfPanels; i++ )
		{
			value[i] << "Images/mission6/SC_ART_ChatPannels" << i+1 <<  ".png";		
		}
	}

	//LoadBackground("images/mission1/SC_ART_ChatPannel1_SRC.png");

}

int ChatSystem::Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music)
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
						case SDLK_RETURN:
							currentChatPanel++;
							if (currentChatPanel >= numOfPanels)
							{
								return 0;
							}
							break;
						case SDLK_ESCAPE:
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
		
		// draw the menu to the screen 
		LoadBackground(value[currentChatPanel].str().c_str(), 0, SCREEN_HEIGHT - 200);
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