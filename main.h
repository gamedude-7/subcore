#ifndef INC_MAIN_H
#define INC_MAIN_H

#include "Definitions.h"
#include "Sprite.h"
#include "Submarine.h"
#include "Particle.h"
#include "subWeapons.h"
#include "menu.h"
#include "sdlsound.h"
#include "sdlmusic.h"
#include "framecounter.h"
#include "submotion.h"
#include "subcoremap.h"
#include "sdlffmovie.h"
#include "subcoregame.h"
#include "sdlslide.h"
#include "sdlmovie.h"

// the pixel hype logo
SDLSlide *logo;

// menus
SDLMenu *main_menu;

// maps
SubCoreMap *maps;

// current game mode
int gameMode = 0;

// the primary surface for game drawing
SDL_Surface *screen;

// main font for printing text to screen
TTF_Font *Font = NULL;

// Load all SDL libraries needed
int LoadSDL();
void UnloadSDL();

// load fonts
int LoadFonts();
void UnloadFonts();

// load all menus
//int LoadMenus();
//void UnloadMenus();

DWORD WINAPI Load_Thread(LPVOID data);
HANDLE thread_handle;  // this is the handle to the thread
DWORD  thread_id;      // this is the id of the thread
SDL_FFMovie Movie;
#endif /* INC_MAIN_H */