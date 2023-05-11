#include "main.h"

using namespace std;

// FUNCTIONS //////////////////////////////////////////////////////////////////////////////

DWORD WINAPI Load_Thread(LPVOID data)
{
// this thread function simply prints out data 25 times with a slight delay

//for (int index=0; index<25; index++)
//	{
//	printf("%d ",data); // output a single character
//	Sleep(100);         // sleep a little to slow things down
//	} // end for index
Movie.Run(screen, 0, 0, "Movies/SC_CIN_Opening.mpeg");

// just return the data sent to the thread function

return((DWORD)data);

} // end Printer_Thread
#ifdef _DEBUG
int main(int argc, char *argv[])
#else
int CALLBACK WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
#endif
{
	bool done = false;

	logo = NULL;

	if(LoadSDL() == 0)
	{
		if(LoadFonts() != 0)
		{
			MessageBox(GetActiveWindow(), "Failed to initialize fonts", "Fatal error", MB_OK | MB_ICONSTOP);
			done = true;
		}
	}
	else
	{
		MessageBox(GetActiveWindow(), "Failed to initialize SDL", "Fatal error", MB_OK | MB_ICONSTOP);
		done = true;
	}
	srand ( (unsigned int) time(NULL) );
//	gameMode = LEVEL_1;	
//	gameMode = LEVEL_2;	
//	gameMode = LEVEL_3;	
//	gameMode = LEVEL_4;	
//	gameMode = LEVEL_5;
//	gameMode = LEVEL_6;
	
	gameMode = MAIN_MENU;	
	while(!done)
	{
		/** update game loop */
		switch(gameMode)
		{
			case MAIN_MENU:
			{
				int ret = 0;

				main_menu = new SDLMenu("Images/Menus/SC_MNU_TitleBakcground.png");

				if(main_menu->AddButton("Images/Menus/SC_BTN_START_COLD.png", "Images/Menus/SC_BTN_START_HOT.png", 135, 97, LEVEL_1) != 0)
					ret = -1;
				if(main_menu->AddButton("Images/Menus/SC_BTN_EXTRA_COLD.png", "Images/Menus/SC_BTN_EXTRA_HOT.png", 116, 259, MAIN_MENU) != 0) // change later
					ret = -1;
				if(main_menu->AddButton("Images/Menus/SC_BTN_EXIT_COLD.png", "Images/Menus/SC_BTN_EXIT_HOT.png", 97, 441, EXIT_GAME) != 0)
					ret = -1;

				if(ret == 0)
				{
					int btn_id = main_menu->Run(screen, false, false, true);
					if(btn_id != 0xFFFFFFFF)
						gameMode = btn_id;
				}

				delete main_menu;

				break;
			}
			case MOVIE_7:
			{
				SDL_FFMovie Movie;
				if(Movie.Run(screen, 0, 0, "Movies/SC_CIN_Final.mpeg") == 0)
					gameMode = MAIN_MENU;
				break;
			}
			case LEVEL_1:
			{
				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_Deepsville.scmp",
								  "maps/SC_LEVEL_DeepsVille_Background.png",
								  "maps/SC_LEVEL_DeepsVille_Midground.png",
								  "maps\\SC_LEVEL_DeepsVille_Forground.png",
								  LEVEL_1);

				SDL_Movie movie;
				movie.Run(screen, 0, 0, "Movies/SC_CIN_Opening.mpeg", map, &data);
				//assert(movie.Run(screen, 0, 0, "Movies/SC_CIN_Opening.mpeg", map, &data) == 0);

				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = LEVEL_2;
						break;
					case GR_RESTART:
						gameMode = LEVEL_1;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;

				break;
			}
			case LEVEL_2:
			{
				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_ShadowReef.scmp",
								  "maps/SC_LEVEL_ShadowReef_Background.png",
								  "maps/SC_LEVEL_ShadowReef_Midground.png",
								  "maps\\SC_LEVEL_ShadowReef_Forground.png",
								  LEVEL_2);

				SDL_Movie movie;
				assert(movie.Run(screen, 0, 0, "Movies/SC_CIN_Loading_ShadowReef.mpeg", map, &data) == 0);
		
				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = LEVEL_3;
						break;
					case GR_RESTART:
						gameMode = LEVEL_2;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;

				break;
			}
			case LEVEL_3:
			{

				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_Forrest.scmp",
								  "maps/SC_LEVEL_Forest_Background.png",
								  "maps/SC_LEVEL_Forest_Midground.png",
								  "maps\\SC_LEVEL_Forest_Forground.png",
								  LEVEL_3);

				SDL_Movie movie;
				assert(movie.Run(screen, 0, 0, "Movies/SC_CIN_Loading_Forest.mpeg", map, &data) == 0);

				// LOAD LEVEL 3		

				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = LEVEL_4;
						break;
					case GR_RESTART:
						gameMode = LEVEL_3;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;
				
				break;
			}
			case LEVEL_4:
			{
				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_DeepCave.scmp",
								  "maps/SC_LEVEL_DeepCave_Background.png",
								  "maps/SC_LEVEL_DeepCave_Midground.png",
								  "maps\\SC_LEVEL_DeepCave_Forground.png",
								  LEVEL_4);

				SDL_Movie movie;
				assert(movie.Run(screen, 0, 0,  "Movies/SC_CIN_Loading_DeepCave.mpeg", map, &data) == 0);
			
				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = LEVEL_5;
						break;
					case GR_RESTART:
						gameMode = LEVEL_4;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;
				
				break;
			}
			case LEVEL_5:
			{
				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_ProcessingFacility.scmp",
								  "Images/LevelBackground.png",
								  "maps/SC_LEVEL_ProcessingFacility_Midground.png",
								  "maps\\SC_LEVEL_ProcessingFacility_Forground.png",
								  LEVEL_5);

				SDL_Movie movie;
				assert(movie.Run(screen, 0, 0, "Movies/SC_CIN_Loading_ProcessingFacility.mpeg", map, &data) == 0);

				// LOAD LEVEL 5				

				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = LEVEL_6;
						break;
					case GR_RESTART:
						gameMode = LEVEL_5;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;
				
				break;
			}
			case LEVEL_6:
			{
				SubCoreMap *map = new SubCoreMap;

				MapData data(map, "maps\\SC_LEVEL_CoreShaft.scmp",
								  "maps/SC_LEVEL_CoreShaft_BackGround.png",
								  "maps/SC_LEVEL_CoreShaft_MidGround.png",
								  "maps\\SC_LEVEL_CoreShaft_Forground.png",
								  LEVEL_6);

				SDL_Movie movie;
				assert(movie.Run(screen, 0, 0, "Movies/SC_CIN_Loading_CoreShaft.mpeg", map, &data) == 0);

				SubCoreGame Game;
				int res = Game.Run(map, screen);
				switch(res)
				{
					case GR_WIN:
						gameMode = MOVIE_7;
						break;
					case GR_RESTART:
						gameMode = LEVEL_6;
						break;
					case GR_EXIT:
						gameMode = MAIN_MENU;
						break;
					case GR_ERROR:
						gameMode = GAME_ERROR;
						break;
					case GR_EXITGAME:
						gameMode = EXIT_GAME;
						break;
				}

				delete map;
				
				break;
			}
			case GAME_ERROR:
				MessageBox(GetActiveWindow(), "An error has occured. SubCore will terminate.", "Error", MB_OK | MB_ICONSTOP);
			case EXIT_GAME:
			{
				// exit the game completely
				done = true;
				break;
			}
		}
	}

	UnloadFonts();
	UnloadSDL();

	return 0;
}

int LoadSDL()
{
	int ret = 0;

	// initialize the main SDL library
	if(SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) != 0)
	{
		fprintf(stderr, "Unable to initialize SDL: %s\n", SDL_GetError());
		ret = -1;
	}

	// create the game's main window
	screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_FULLSCREEN );
	//screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE);
	if(screen == NULL)
	{
		fprintf(stderr, "Unable to set 800x600 video: %s\n", SDL_GetError());
		ret = -1;
	}

	// load the pixel hype logo
	if(ret == 0)
	{
		// set this program's icon
		HANDLE icon = LoadImage(GetModuleHandle(NULL), "Images/sub.ico", IMAGE_ICON, 32, 32, LR_LOADFROMFILE);
		SendMessage(GetActiveWindow(), WM_SETICON, ICON_BIG, (LPARAM)icon);
		SendMessage(GetActiveWindow(), WM_SETICON, ICON_SMALL, (LPARAM)icon);

		// set the window title bar text
		SDL_WM_SetCaption("Sub Core", "Sub Core");

		// load the pixel hype logo from file
		logo = new SDLSlide("Images/SC_ART_PixelHypeLogo.png");
		
		// display the pixel hype logo while the rest of the game loads
		logo->DisplayOnce(screen);
		
		// the logo is already on the screen, and can be deleted
		if(logo) delete logo;
		logo = NULL;
	}

	// initialize mp3 decoder
	if((Mix_Init(MIX_INIT_MP3) & MIX_INIT_MP3) == 0)
	{
		fprintf(stderr, "Unable to initialize audio: %s\n", Mix_GetError());
		ret = -1;
	}

	// initialize the SDL font library
	if(TTF_Init() != 0)
	{
		fprintf(stderr, "Unable to initialize SDL: %s\n", SDL_GetError());
		ret = -1;
	}

	// if anything failed to initialize, do cleanup. game will exit.
	if(ret != 0)
	{
		UnloadSDL();
	}

	return ret;
}

void UnloadSDL()
{
	if(screen != NULL)
	{
		SDL_FreeSurface(screen);
		screen = NULL;
	}

	Mix_Quit();
	TTF_Quit();
	SDL_Quit();
}

int LoadFonts()
{
	int ret  = 0;

	Font = TTF_OpenFont("arial.ttf", 36);
	if(Font == NULL) 
	{
		/** Could not open font **/
		printf("TTF_OpenFont: %s\n", TTF_GetError());
		ret = -1;
	}
	else
	{
		/** Set the style and message for the text **/
		TTF_SetFontStyle(Font, TTF_STYLE_BOLD);
	}

	return 0;
}

void UnloadFonts()
{
	if(Font != NULL)
	{
		TTF_CloseFont(Font);
		Font = NULL;
	}
}