#ifndef INC_SUBCOREGAME_H
#define INC_SUBCOREGAME_H


#include "Definitions.h"

#include "menu.h"
#include "sdlsound.h"
#include "sdlmusic.h"
#include "framecounter.h"
#include "Sprite.h"
#include "Particle.h"

#include "Submarine.h"
#include "submotion.h"
#include "subWeapons.h"
#include "subcoremap.h"
#include "SubCoreHUD.h"
#include "ChatSystem.h"
#include "MiniMap.h"

enum GAMERESULT
{
	GR_ERROR = -1,
	GR_WIN,
	GR_RESTART,
	GR_EXIT, // to menu screen
	GR_EXITGAME, // exit the game completely
	GR_RESUME
};

class SubCoreGame
{
public:

	SubCoreGame();
	~SubCoreGame();

	int Run(SubCoreMap *map, SDL_Surface *screen);

private:
	
	Submarine *submarine;
	Weapon *subLaser;
	Pulse *subPulse;
	SubMotion *subMotion;
	SubCoreMap *pMap;	// pointer to current map
	FrameCounter *fCounter;
	SDLMenu *pauseMenu;
	SDLMenu *deathMenu;
	MiniMap *miniMapMenu;
	ChatSystem *chatSystem;
	SubCoreHUD *hud;

	bool speedBurstOn;


	ParticleSystem *particles;
	
	Sprite *rock1;
	Sprite *rock2;
	Sprite *rock3;
	Sprite *spark;
	Sprite *bubble;
	Sprite *explosion;
	Sprite *powerBar;


	//explosion = new Sprite("Images/SC_SPRITE_SubExplosion.png", 0, 0, 240, 240, 1, 15, -1);

	//Sprite* mission1ChatPanels[8];
	//int currentChatPanel;
	
	SDLMusic *music;
	SDLSound *sndCollect;
	SDLSound *sndCollide;
	SDLSound *sndLaser;
	SDLSound *sndPulse;
	SDLSound *sndPlasma;
	SDLSound *sndItemAcquired;
	SDLSound *sndSonar;	
	SDLSound *sndUnderWaterExplosion;
	SDLSound *sndGlassBreak;
	SDLSound *sndBoost;
	SDLSound *sndRocksFalling;
	SDLSound *sndCurrents;
	SDLSound *sndElectricity;
	SDLSound *sndPirateShipEngine;

	int ore_collected;
	int crystals_collected;
	int fish_collected;
	int civilians_collected;
	int laserdrills_collected;
	int campaignsigns_destroyed;
	int pirateships_destroyed;
	int generators_destroyed;
	int mapregions_reached;
	int minimumNitroNeeded;
	
	void Draw(SDL_Surface *screen);

	int LoadAudio();
	void UnloadAudio();
	
	int LoadSprites();
	void UnloadSprites();
	bool LevelComplete();

};

#endif /* INC_SUBCOREGAME_H */
