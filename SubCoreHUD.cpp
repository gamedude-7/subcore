#include "SubCoreHUD.h"


SubCoreHUD::SubCoreHUD(SDL_Surface *scr, SubCoreMap *map)
{
	int ret = 0;

	screen = scr;
	weaponType = 2;

	SDL_Color white = {0xFF, 0xFF, 0xFF};
	text = new SDLFont("arial.ttf", 32, white, TTF_STYLE_BOLD);
	
	const int gap = 60;
	int y = 3;

	hudLaser = new Sprite("Images/SC_SPRITE_HudLaser.png",0, SCREEN_HEIGHT-50);

	hudSonicPulse = new Sprite("Images/SC_SPRITE_HudSonic.png",0, SCREEN_HEIGHT-50);

	if ( map->crystals.size() > 0 )
	{
		crystalIcon = new Sprite("Images/SC_ART_Hud_Crystal.png", 3, y);
		y += gap;
	}

	if ( map->ore.size() > 0 )
	{
		oreIcon = new Sprite("Images/SC_ART_Hud_Ore.png", 3, y);
		y += gap;
	}

	if ( map->fishes.size() > 0 )
	{
		fishIcon = new Sprite("Images/SC_ART_Hud_Fish.png", 3, y);
		y += gap;
	}

	if ( map->generators.size() > 0 )
	{
		generatorIcon = new Sprite("Images/SC_ART_Hud_Generator.png", 3, y); 
		y += gap;
	}

	if ( map->campaignsigns.size() > 0 )
	{
		campaignSignIcon = new Sprite("Images/SC_ART_Hud_Sign.png", 3, y); 
		y += gap;
	}

	if ( map->civilians.size() > 0 )
	{
		civilianIcon = new Sprite("Images/SC_ART_Hud_Civilian.png", 3, y); 	
		y += gap;
	}

	if ( map->laserdrills.size() > 0 )
	{
		laserDrillIcon = new Sprite("Images/SC_ART_Hud_LaserDrill.png", 3, y); 	
	}

	numOfCrystals = 0;
	numOfOre = 0;
	numOfFish = 0;
	numOfGenerators = 0;
	numOfCampaignSigns = 0;
	numOfCivilians = 0;
	numOfLaserDrills = 0;

	crackIndex = 0;
	screenCracks = new Sprite[9];
	
	if(screenCracks[0].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_01.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[1].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_02.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[2].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_03.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[3].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_04.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[4].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_05.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[5].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_06.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[6].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_07.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[7].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_08.png", 0, 0) != 0)
		ret = -1;
	if(screenCracks[8].Init("Images/ScreenCracks/SC_SPRITE_HudCrack_09.png", 0, 0) != 0)
		ret = -1;	

	//miniMap = new SubCoreMiniMap;
	pMap = map;

	// do cleanup if any loads failed
	if(ret != 0)
	{
		delete [] screenCracks;
		screenCracks = NULL;
	}

	if(ret != 0)
	{
		delete [] screenCracks;
		screenCracks = NULL;
	}
}

SubCoreHUD::~SubCoreHUD()
{
	if(screenCracks != NULL) delete [] screenCracks;
	//if(miniMap != NULL) delete miniMap;
	if( hudLaser != NULL ) delete hudLaser;
	if( hudSonicPulse != NULL ) delete hudSonicPulse;

	if ( pMap->crystals.size() > 0 )
	{
		if(crystalIcon != NULL) delete crystalIcon;
	}

	if ( pMap->ore.size() > 0 )
	{
		if(oreIcon != NULL) delete oreIcon;
	}

	if ( pMap->fishes.size() > 0 )
	{
		if(fishIcon != NULL) delete fishIcon;
	}

	if ( pMap->generators.size() > 0 )
	{
		if(generatorIcon != NULL) delete generatorIcon;
	}

	if ( pMap->campaignsigns.size() > 0 )
	{
		if(campaignSignIcon != NULL) delete campaignSignIcon;
	}

	if ( pMap->civilians.size() > 0 )
	{
		if(civilianIcon != NULL) delete civilianIcon;
	}

	if ( pMap->laserdrills.size() > 0 )
	{
		if(laserDrillIcon!= NULL) delete laserDrillIcon;
	}

	
}

//int SubCoreHUD::LoadMiniMap(int x, int y, const char *fn_background, const char *fn_map, const char *fn_cover)
//{
//	int ret = 0;
//
//	miniMap->Destroy();
//
//	if(miniMap->Initialize(x, y, fn_background, fn_map, fn_cover) != 0)
//	{
//		ret = -1;
//	} 
//
//	return ret;
//
//}
// go to next screen crack sprite
int SubCoreHUD::CrackScreen()
{
	int ret = 0;

	if(crackIndex < 9)
	{
		// you lost health!
		crackIndex++;
		ret = 0;
	}
	else // crackIndex >= 9
	{
		// you are dead!
		ret = -1;
	}
	return ret;
}

void SubCoreHUD::FixScreen()
{	
	crackIndex = 0;
}

void SubCoreHUD::Draw()
{
	if (weaponType==2)
	{
		hudLaser->Draw(screen);
	}
	else
	{
		hudSonicPulse->Draw(screen);
	}
	SDL_Rect rc_dest = {60, 0, 60, 60};
	
	std::stringstream value;

	// draw the screen cracks and burns
	if(crackIndex > 0)
	{
		screenCracks[crackIndex - 1].Draw(screen);
	}		

	if ( pMap->crystals.size() > 0 )
	{
		// draw the crystal icon and amount of crystal collected
		crystalIcon->Draw(screen);
		value << numOfCrystals << "/" << pMap->crystals.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);		
		
		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->ore.size() > 0 )
	{
		// draw the ore icon and the amount of ore collected
		oreIcon->Draw(screen);
		value << numOfOre << "/" << pMap->ore.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);

		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->fishes.size() > 0 )
	{
		// draw the fish icon and the amount of fishes collected
		fishIcon->Draw(screen);
		value << numOfFish << "/" << pMap->fishes.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);
		
		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->generators.size() > 0 )
	{
		// draw the campaign sign icon and amount of campaign signs destroyed
		generatorIcon->Draw(screen);
		value << numOfGenerators << "/" << pMap->generators.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);
		
		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->campaignsigns.size() > 0 )
	{
		// draw the campaign sign icon and the amount of campaign signs collected	
		campaignSignIcon->Draw(screen);
		value << numOfCampaignSigns << "/" << pMap->campaignsigns.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);

		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->civilians.size() > 0 )
	{
		// draw the civilian icon and amount of civilians collected	
		civilianIcon->Draw(screen);
		value << numOfCivilians << "/" << pMap->civilians.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);

		// make space for next 
		value.str("");
		rc_dest.y += 60;
	}

	if ( pMap->laserdrills.size() > 0 )
	{
		// draw the laser drill icon and 
		laserDrillIcon->Draw(screen);
		value << numOfLaserDrills << "/" << pMap->laserdrills.size();
		text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);
	}

	// draw the mini map on the screen
	/*if (miniMap->isVisible())
	{
		miniMap->Draw(screen);
	}*/

	
}

void SubCoreHUD::SetWeaponType( int w)
{
	weaponType = w;
}

//void SubCoreHUD::Update(Vector2D player,  double world_width, double world_height, double fCounterScale)
//{
//	//double x = -player.x + (screen->w / 2) + miniMap->map->getX();
//	//double y = -player.y + (screen->h / 2) + miniMap->map->getY();
//
//	/*double x = miniMap->map->getX() + player.x/world_width*miniMap->map->GetBounds().w;
//	double y = miniMap->map->getY() + player.y/world_height*miniMap->map->GetBounds().h;
//	miniMap->SetTickPos((int)x, (int)y);*/
//}

//void SubCoreHUD::ShowMiniMap()
//{
//	miniMap->Show();
//}
//
//void SubCoreHUD::HideMinimap()
//{
//	miniMap->Hide();
//}

bool SubCoreHUD::isMiniMapVisible()
{
	return miniMap->isVisible();
}
void SubCoreHUD::AddOre()
{
	numOfOre++;
}

void SubCoreHUD::AddCrystal()
{
	numOfCrystals++;
}

void SubCoreHUD::AddFish()
{
	numOfFish++;
}

void SubCoreHUD::AddGenerator()
{
	numOfGenerators++;
}

void SubCoreHUD::AddCampaignSign()
{
	numOfCampaignSigns++;
}

void SubCoreHUD::AddCivilian()
{
	numOfCivilians++;
}

void SubCoreHUD::AddLaserDrill()
{
	numOfLaserDrills++;
}

int UseNitro(double n)
{
	return 0;
}

