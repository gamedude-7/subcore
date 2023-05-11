#ifndef INC_HUD_H
#define INC_HUD_H

#include <sstream>
#include "Definitions.h"
#include "Sprite.h"
#include "sdlfont.h"
#include "SubCoreMiniMap.h"
#include "subcoremap.h"

class SubCoreHUD
{
public:

	SubCoreHUD(SDL_Surface *scr, SubCoreMap *map); // pass screen to this constructor
	~SubCoreHUD();

	//void Update(Vector2D player, double width, double world_height, double fCounterScale = 1.0f);
	void Draw();

	//int LoadMiniMap(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover);

	int CrackScreen();
	int BurnScreen();
	void FixScreen();

	/*void ShowMiniMap();
	void HideMinimap();*/
	bool isMiniMapVisible();

	void AddOre();
	void AddCrystal();
	void AddFish();
	void AddGenerator();
	void AddCampaignSign();
	void AddCivilian();
	void AddLaserDrill();

	void AddAmmo();
	int UseAmmo(int nAmmo);

	int UseNitro(double n);
	void SetWeaponType( int w);
private:
	Sprite *screenCracks; //fcounter->AdjustValue(nitroUsePerFrame)
	int crackIndex; // 0 to 9

	//Sprite *screenBurns; //fcounter->AdjustValue(nitroUsePerFrame)
	//int burnIndex; // 0 to 9

	// the minimap of the current level
	SubCoreMiniMap *miniMap;
	SubCoreMap *pMap;

	// the destination surface for drawing
	SDL_Surface *screen;

	// the text for the HUD
	SDL_Color *color; 
	SDLFont *text;

	// the items collected
	int numOfCrystals;
	int numOfOre;
	int numOfFish;
	int numOfGenerators;
	int numOfCampaignSigns;
	int numOfCivilians;
	int numOfLaserDrills;

	int weaponType;

	// the sprites for the item collection display
	Sprite *crystalIcon;
	Sprite *oreIcon;	
	Sprite *fishIcon;	
	Sprite *generatorIcon; 
	Sprite *campaignSignIcon; 
	Sprite *civilianIcon;
	Sprite *laserDrillIcon;
	Sprite *hudLaser;
	Sprite *hudSonicPulse;

	SDL_Rect playerTick;

};

#endif