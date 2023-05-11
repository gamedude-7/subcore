#include "subcoregame.h"

int weaponType = 2;
bool fullscreen = false;
const Uint16 laserFrameTable[15][15] =
{
	{3, 3, 4, 4, 5, 5, 6, 6, 6, 7, 7, 8, 8, 9, 9},
	{3, 3, 3, 4, 4, 5, 5, 6, 7, 7, 8, 8, 9, 9, 9},
	{2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 9, 9, 10},
	{2, 2, 2, 3, 4, 5, 6, 6, 6, 7, 8, 9, 10, 10, 10},
	{1, 2, 2, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 10, 11},
	{1, 1, 1, 1, 2, 3, 5, 6, 7, 9, 10, 11, 11, 11, 11},
	{0, 1, 1, 0, 1, 1, 3, 6, 9, 11, 11, 12, 12, 11, 12},
	{0, 0, 0, 0, 0, 0, 0, 18, 12, 12, 12, 12, 12, 12, 12},
	{0, 23, 23, 23, 23, 23, 21, 18, 15, 13, 13, 12, 12, 13, 12},
	{23, 23, 23, 23, 22, 21, 19, 18, 17, 15, 14, 13, 13, 13, 13},
	{23, 22, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 14, 13},
	{22, 22, 22, 21, 20, 19, 18, 18, 18, 17, 16, 15, 14, 14, 14},
	{22, 21, 21, 20, 19, 19, 18, 18, 18, 17, 17, 16, 15, 15, 14},
	{21, 21, 20, 20, 19, 19, 18, 18, 18, 17, 17, 16, 16, 15, 15},
	{21, 21, 20, 20, 19, 19, 18, 18, 18, 17, 17, 16, 16, 15, 15}
};

const Uint16 pulseTable[15][15] =
{
	{5, 5, 4, 4, 4, 4, 3, 3, 3, 2, 2, 2, 2, 1, 1},
	{5, 5, 5, 4, 4, 4, 4, 3, 2, 2, 2, 2, 1, 1, 1},
	{5, 5, 5, 4, 4, 4, 4, 3, 3, 2, 2, 2, 1, 1, 1},
	{5, 5, 5, 5, 4, 4, 3, 3, 3, 2, 2, 1, 1, 1, 1},
	{5, 5, 5, 5, 5, 4, 4, 3, 2, 2, 1, 1, 1, 1, 1},
	{5, 5, 5, 5, 5, 5, 5, 3, 2, 1, 1, 1, 1, 1, 1},
	{6, 5, 5, 5, 5, 5, 5, 3, 1, 1, 1, 0, 0, 1, 0},
	{6, 6, 6, 6, 6, 6, 6, 9, 0, 0, 0, 0, 0, 0, 0},
	{6, 7, 7, 7, 7, 7, 7, 9, 10, 11, 11, 0, 0, 11, 0},
	{7, 7, 7, 7, 7, 7, 8, 9, 10, 10, 11, 11, 11, 11, 11},
	{7, 7, 7, 7, 7, 8, 8, 9, 10, 10, 10, 11, 11, 11, 11},
	{7, 7, 7, 7, 8, 8, 9, 9, 9, 10, 10, 10, 11, 11, 11},
	{7, 7, 7, 8, 8, 8, 9, 9, 9, 10, 10, 10, 10, 10, 11},
	{7, 7, 8, 8, 8, 8, 9, 9, 9, 10, 10, 10, 10, 10, 10},
	{7, 7, 8, 8, 8, 8, 9, 9, 9, 10, 10, 10, 10, 10, 10}
};

SubCoreGame::SubCoreGame()
{
	fCounter = NULL;
	subMotion = NULL;
	pauseMenu = NULL;
	deathMenu = NULL;
	hud = NULL;
	pMap = NULL;
	submarine = NULL;
	particles = NULL;
	subLaser = NULL;	

	sndBoost = NULL;
	rock1 = NULL;
	rock2 = NULL;
	rock3 = NULL;
	spark = NULL;
	bubble = NULL;
	explosion = NULL;
	music = NULL;
	sndCollect = NULL;
	sndCollide = NULL;
	sndLaser = NULL;
	sndRocksFalling = NULL;
	sndPlasma = NULL;
	sndItemAcquired = NULL;
	sndSonar = NULL;
	sndUnderWaterExplosion = NULL;
	sndPirateShipEngine = NULL;
	sndItemAcquired = NULL;
	sndGlassBreak = NULL;
	sndElectricity = NULL;
	sndCurrents = NULL;

	ore_collected = 0;
	crystals_collected = 0;
	fish_collected = 0;
	civilians_collected = 0;
	laserdrills_collected = 0;
	campaignsigns_destroyed = 0;
	pirateships_destroyed = 0;
	generators_destroyed = 0;
	mapregions_reached = 0;
	minimumNitroNeeded = 500;
}

SubCoreGame::~SubCoreGame()
{

}

int SubCoreGame::Run(SubCoreMap *map, SDL_Surface *screen)
{
	
	int ret = MAIN_MENU;

/*** INITIALIZATIONS ***/
	
	// make sure the game has what it needs to start
	if(map == NULL || screen == NULL)
		ret = GR_ERROR;

	// initialize the framecounter(for adjusting things due to changes in framerate)
	fCounter = new FrameCounter(30, 15);

	
	// create minimap menu
	miniMapMenu = new MiniMap(map);

	// create chat system
	chatSystem = new ChatSystem(map);	

	// initialize the new HUD
	hud = new SubCoreHUD(screen, map);
	/*hud->LoadMiniMap(20, 330, "Images/MiniMaps/MiniMap_Background.png",
							  "Images/MiniMaps/MiniMap_DeepsVille.png",
							  "Images/MiniMaps/MiniMap_Ring.png");*/

	//store a pointer to the specified map
	pMap = map;
	Sprite *bg = pMap->GetBackground();
	
	// make sure th map is in it's initial state before starting the game
	//pMap->ResetMap();

	// load the submarine sprite and put it in the center of the screen
	submarine = new Submarine("Images/SC_SPRITE_SubTurns_V2.PNG");
	submarine->setPosition((screen->w / 2) - (submarine->rect.w / 2),
						   (screen->h / 2) - (submarine->rect.h / 2));

	// initialize the sub's motion module
	subMotion = new SubMotion(fCounter);

	//set this map as the subMotion module's current map
	if(subMotion->SetMap(pMap) == false)
		ret = GR_ERROR;

	// load game audio
	if(LoadAudio() != 0)
		ret = GR_ERROR;

	// load game sprites
	if(LoadSprites() != 0)
		ret = GR_ERROR;

	bool gameDone = false;
	bool gamePause = false;
	bool chatDone = false;

//	speedBurstOn = false;
	Uint32 startBurst = 0;
	Uint32 startMapTime = 0;
	//currentChatPanel = 0;
	//fill rect with black before starting game
	SDL_FillRect(screen, NULL, 0);

/*** GAME LOOP ***/

	if(ret != GR_ERROR)
	{
		music->Play();


		while(gameDone == false)
		{			
/*** PROCESS INPUT ***/
			SDL_Event Event;
			while(SDL_PollEvent(&Event) && gameDone == false)
			{
				switch(Event.type)
				{
					case SDL_KEYDOWN:
					{
						switch(Event.key.keysym.sym)
						{
							case SDLK_F11:
							{
								if (fullscreen)
								{
									screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE | SDL_FULLSCREEN );
									fullscreen = false;
								}
								else
								{
									screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, 32, SDL_HWSURFACE );
									fullscreen = true;
								}
							}
							break;
							case SDLK_LSHIFT:
							{															
								if ( submarine->GetNitro() > 500 )
								{
									startBurst = SDL_GetTicks();
									submarine->speedBurst = true;	
									sndBoost->Play();
								}
								else if( submarine->GetNitro() < 500 )
								{

									submarine->speedBurst = false;

								}
								break;
							}														
						}
						break;
					}
					case SDL_KEYUP:
					{
						switch(Event.key.keysym.sym)
						{	
							case SDLK_F10:
							{
								ret = GR_WIN;
								gameDone = true;
							}
							case SDLK_LSHIFT:
							{
								submarine->speedBurst = false;
								break;
							}							
							case SDLK_LCTRL:
							{															
								if ( weaponType == 1)
 									weaponType += 1;
								else
									weaponType -= 1;											
								break;
							}
							case SDLK_ESCAPE:
							{// create the pause menu
								int res = 0;

								pauseMenu = new SDLMenu;
								if(pauseMenu->LoadBackground("Images/Menus/SC_MNU_GameBakcground.png") != 0)
									res = GR_ERROR;
								if(pauseMenu->AddButton("Images/Menus/SC_BTN_RESUME_COLD.png", "Images/Menus/SC_BTN_RESUME_HOT.png", 135, 97, GR_RESUME) != 0)
									res = GR_ERROR;
								if(pauseMenu->AddButton("Images/Menus/SC_BTN_MAINMENU_COLD.png", "Images/Menus/SC_BTN_MAINMENU_HOT.png", 116, 259, GR_EXIT) != 0)
									res = GR_ERROR;
								if(pauseMenu->AddButton("Images/Menus/SC_BTN_EXIT_COLD.png", "Images/Menus/SC_BTN_EXIT_HOT.png", 97, 441, GR_EXITGAME) != 0)
									res = GR_ERROR;

								int id = 0;

								if(res == 0)
								{
									//do not play music because it will interfere with game music.
									id = pauseMenu->Run(screen, true, true, false);
									
									switch(id)
									{
										case GR_EXIT:
											ret = GR_EXIT;
											gameDone = true;
											break;
									
										case GR_EXITGAME:
											ret = GR_EXITGAME;
											gameDone = true;
											break;
										case -1: // if escape or resume was pushed
										default:
											// don't do anything. Just resume the game.
											break;
									}
								}

								delete pauseMenu;

								break;
							}
							case SDLK_m:
							{
								miniMapMenu->Update(subMotion->GetSubPosition(), map->GetForeground()->GetFrameBounds().w, map->GetForeground()->GetFrameBounds().h);
								int returnValue = miniMapMenu->Run(screen, true, true, false);

								switch(returnValue)
								{
									case GR_EXIT:
										ret = GR_EXIT;
										gameDone = true;
										break;
									
									case GR_EXITGAME:
										ret = GR_EXITGAME;
										gameDone = true;
										break;
									case -1: // if escape or resume was pushed
									default:
										// don't do anything. Just resume the game.
										break;
								}
								
								break;
								/*if (hud->isMiniMapVisible() == false)
								{
									hud->Update(subMotion->GetSubPosition(),3122,3904);
									hud->ShowMiniMap();
									sndSonar->Play();
									startMapTime = SDL_GetTicks();
								}
								else
								{
									hud->HideMinimap();
								}*/
							}
						}
						break;
					}
					case SDL_QUIT:
					{
						ret = GR_EXITGAME;
						gameDone = true;
						break;
					}
				}
			}
			
			int width = pMap->GetForeground()->image->w;
			int height =  pMap->GetForeground()->image->h;

			//hud->Update(subMotion->GetSubPosition(),width,height);
			hud->SetWeaponType(weaponType);
			// turn map off if its been more than 5 secs
			/*if (SDL_GetTicks() - startMapTime > 5000)
			{
				hud->HideMinimap();
			}*/
			
			// get a snapshot of the keyboard
			Uint8 *keys = SDL_GetKeyState(NULL);

			// the accumulated damage on the sub
			int subDamage = 0;

			// get the number of frames that should be incremented in all the animations
			int frame_incr = fCounter->GetFrameIncrement();


/*** MOVE ALL ENEMIES TO NEW LOCATIONS ***/

			/*** INCREMENT ANIMATIONS ***/

			// spawn the bubbles for the currents
			for(Uint16 i = 0; i < pMap->currents.size(); i++)
			{				
				pMap->currents[i]->Spawn(bubble, screen);
				pMap->currents[i]->Update((float)fCounter->GetFactor());				
			}
			/*int distanceToCurrent = INT_MAX; 
			int shortestDistance = INT_MAX;
			int tmpDist;
			if (pMap->currents.size() > 0 )
			{
				for (unsigned int i=0; i<pMap->currents.size(); i++)
				{
				
					Vector2D vectorToCurrents = pMap->currents[i]->GetSource() - subMotion->GetSubPosition();
					tmpDist = (int)vectorToCurrents.Length();
					
					if (  tmpDist < shortestDistance)
					{
						distanceToCurrent = tmpDist; 
						shortestDistance = tmpDist;
					}
				}*/
				//
				//
				////float volume = ((1200.0f-(float)distanceToCurrent)/1200.0f)/1.50f;
				//float volume = ((1200.0f-(float)distanceToCurrent)/1200.0f)/8.0f;
				//cout << "Volume: " << volume <<endl;
				//cout << "Distance: " << distanceToCurrent <<endl;
				//sndSonar->SetVolume(volume);
				
				
				//if (distanceToCurrent < 1000 )
				//{
				//	sndCurrents->SetVolume(0.2);
				////	sndCurrents->SetVolume(0.1);
				//	sndCurrents->Play();
				//}
					//sndSonar->Play();														
				
			//}
			// update the particle positions
			particles->Update((float)fCounter->GetFactor());

			for (Uint16 i = 0; i < pMap->fishes.size(); i++)
			{			
				Sprite *fg =  pMap->GetForeground();
				if(weaponType == 1 && subPulse->CheckPulseCollision((Sprite*)pMap->fishes[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
				{	
					// a laser beam hit this fish
					sndUnderWaterExplosion->Play();					
					pMap->fishes[i]->Freeze();
				}				
				else
				{										
					pMap->fishes[i]->Update(fCounter->GetFactor(), frame_incr);
				}				
			}

			for(Uint16 i = 0; i < pMap->drones.size(); i++)
			{			
				pMap->drones[i]->UpdateState(subMotion->GetSubPosition(), fCounter->GetFactor());
			}

			for(Uint16 i = 0; i < pMap->eels.size(); i++)
			{			
				pMap->eels[i]->UpdateState(subMotion->GetSubPosition(), fCounter->GetFactor(), frame_incr);
			}
			
			for(Uint16 i = 0; i < pMap->anglerfishes.size(); i++)
			{			
				pMap->anglerfishes[i]->UpdateState(subMotion->GetSubPosition(), fCounter->GetFactor());
			}
			
			for(Uint16 i = 0; i < pMap->electricsurges.size(); i++)
			{			
				bool playElectricSurgeSound = false;
				pMap->electricsurges[i]->Update(frame_incr, playElectricSurgeSound);
				if ( playElectricSurgeSound )
				{
					sndElectricity->SetVolume(0.05f);
					sndElectricity->Play();
				}
			}

			for(Uint16 i = 0; i < pMap->stingrays.size(); i++)
			{			
				pMap->stingrays[i]->UpdateState(subMotion->GetSubPosition(), fCounter->GetFactor(), frame_incr);
			}			
			
			/*for(Uint16 i = 0; i < pMap->pirateships.size(); i++)
			{			
				pMap->pirateships[i]->Detect(subMotion->GetSubPosition());				
			}*/
			if ( pMap->pirateships.size() > 0)
			{
				Vector2D vectorToPirateShip = pMap->pirateships[0]->position - subMotion->GetSubPosition();
				if (vectorToPirateShip.Length() < 100 )
				{
					sndPirateShipEngine->Play();
				}
			}			

/*** FIRE ALL ENEMY WEAPONS ***/

			Turret *turret;
			Vector2D turretDirection;
			
			for(Uint32 i = 0; i < pMap->turrets.size(); i++)
			{			
				
				turret = pMap->turrets[i];
			
				if(turret->isVisible() == true)
				{
					if ( turret->plasmaBall->TimeSinceFired() > turret->plasmaBall->GetWeaponCoolTime())
					{
						turret->Detect(subMotion->GetSubPosition());
						sndPlasma->Play();
					}
					turret->Update(fCounter->GetFactor());									
				}
				else
				{
					if (turret != NULL)
					{
						turret->plasmaBall->ClearBullets();
					}
				}		
			}

			for(Uint16 i = 0; i < pMap->electricsurges.size(); i++)
			{				
				if(pMap->electricsurges[i]->getCurrentFrame() <= 8)
				{
					if(submarine->CheckCollision((Sprite*)pMap->electricsurges[i]) == true)
					{
						sndUnderWaterExplosion->Play();						
						subDamage += 1;
					}
				}
			}

/*******************************/
/*** START SUB STATE MACHINE ***/

			if(submarine->IsDead() == false)		/* IF SUB IS ALIVE */
			{

	/*** UPDATE SUBMARINE DIRECTION ***/

				// calculate submarine's new direction
				submarine->direction = Vector2D(0, 0);

				if(keys[SDLK_LEFT])		submarine->direction.x -= 1.0;
				if(keys[SDLK_RIGHT])	submarine->direction.x += 1.0;
				if(keys[SDLK_UP])		submarine->direction.y -= 1.0;
				if(keys[SDLK_DOWN])		submarine->direction.y += 1.0;

	/*** ANIMATE THE SUB TO POINT IN THE RIGHT DIRECTION ***/

				submarine->AnimateToDirection(submarine->direction, frame_incr);

	/*** MOVE THE SUB AND DO COLLISION DETECTION ***/
				
				if(subMotion->Move(submarine->direction, submarine->speedBurst) == false) // returns false if the sub hit the wall
				{
					// play the sound of hitting the wall
					sndRocksFalling->Play();
					//sndCollide->Play();
					
					// add 10 damage to the sub
					subDamage += 10;

					// finds the location of where the ship hit the rocks
					Vector2D collisionPt = subMotion->getCollisionInfo().base + subMotion->getCollisionInfo().contact_point;

					// makes rock particals. there are 3 diffrent rock images so thus 3 diffrent functions.
					particles->Generate(rock1, screen, (float)collisionPt.x, (float)collisionPt.y, 3, 0, 0.4);
					particles->Generate(rock2, screen, (float)collisionPt.x, (float)collisionPt.y, 2, 0, 0.3);
					particles->Generate(rock3, screen, (float)collisionPt.x, (float)collisionPt.y, 1, 0, 0.2);
				}

	/*** RECHARGE THE SUBMARINE'S LASER WEAPON IF THE R KEY IS PRESSED ***/

			/*	if(keys[SDLK_r] && subLaser->GetAmmoRemaining() < subLaser->GetMaxAmmo())
				{
					sndRecharge->Play();
					subLaser->Reload();
				}*/

	/*** FIRE THE SUBMARINE'S LASER WEAPON ***/

				
		/*	if(keys[SDLK_TAB])
			{
				if ( weaponType == 1)
 					weaponType += 1;
				else
					weaponType -= 1;
			}
*/
		/*	if(keys[SDLK_2])
			{
				weaponType = 2;
			}*/

			if(keys[SDLK_SPACE] && weaponType == 1)
				{
					if(subPulse->TimeSinceFired() > LASER_COOL && submarine->GetNitro() > 40)
					{
						// get the submarine's current spritesheet frame and row
						Uint16 row = submarine->getRow();
						Uint16 column = submarine->getCurrentFrame();
					
						int pulseRow = 0, pulseFrame = 0;

						if(row == 7 && column == 7)
						{
							pulseRow = -1;													
						}
						else
						{
							pulseRow = pulseTable[row][column];												
						}						
					
						sndPulse->Play();
						
						subPulse->Fire(subMotion->GetSubPosition(), submarine->GetSpriteDirection(), pulseRow, LASER_SPEED);
						submarine->useNitro(40);
					}
				}

			if(keys[SDLK_SPACE] && weaponType == 2)
				{
					if(subLaser->TimeSinceFired() > LASER_COOL && submarine->GetNitro() > 40)
					{
						// get the submarine's current spritesheet frame and row
						Uint16 row = submarine->getRow();
						Uint16 column = submarine->getCurrentFrame();
					
						int laserFrame;

						if(row == 7 && column == 7)
						{
							laserFrame = -1;								
						}
						else
						{
							laserFrame = laserFrameTable[row][column];
						}
					
						sndLaser->Play();
						subLaser->Fire(subMotion->GetSubPosition(), submarine->GetSpriteDirection(), laserFrame, LASER_SPEED);
						submarine->useNitro(40);
					}
				}				

				if(keys[SDLK_LSHIFT])
				{
					
					if ( submarine->GetNitro() >= minimumNitroNeeded )
					{
						minimumNitroNeeded = 500;
						submarine->speedBurst = true;
						submarine->useNitro(1.8);
					}
					else if( submarine->GetNitro() < minimumNitroNeeded )
					{			
						minimumNitroNeeded = 750;
						submarine->speedBurst = false;
					}		
				}

				// update the laser beam's position
				if(weaponType == 2)
				{
					subLaser->UpdateBullets(pMap->borders, fCounter->GetFactor() );		
					Vector2D contactPoint;
					if ( subLaser->CheckLaserCollision(pMap->GetForeground(), map->GetForeground()->getX(), map->GetForeground()->getY(), &contactPoint) )
					{
							particles->Generate(spark, screen,
											(float)contactPoint.x,
											(float)contactPoint.y,
											10, 0, 0.02f, 3.0f);
					}
					
				}
				if(weaponType == 1) // sonic
				{
					subPulse->UpdatePulse(subMotion->GetSubPosition(), fCounter->GetFactor());
				}
				submarine->CheckNitro();
	/*** CHECK ALL WEAPON'S FIRE COLLISIONS ***/
				
				Sprite *fg =  pMap->GetForeground();

		/*** TURRET VS SUB ***/

				for(Uint16 i = 0; i < pMap->turrets.size(); i++)
				{
					if(subLaser->CheckLaserCollision((Sprite*)pMap->turrets[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						// a laser beam hit this turret
						sndUnderWaterExplosion->Play();
						particles->Generate(spark, screen,
											(float)pMap->turrets[i]->GetPosition().x,
											(float)pMap->turrets[i]->GetPosition().y,
											150, 0, 0.02, 3.0f);
						pMap->turrets[i]->SetVisible(false);
						pMap->turrets[i]->Kill();
					}
					
					// check if turret's laser hits the sub
					if (pMap->turrets[i]->plasmaBall->CheckLaserCollision(submarine, fg->getX(), fg->getY()))
					{
						sndUnderWaterExplosion->Play();
						subDamage += TURRET_DAMAGE;
					}
					else if (pMap->turrets[i]->plasmaBall->CheckLaserCollision(pMap->GetForeground(), fg->getX(), fg->getY()))
					{
					}
				}

		/*** DRONES VS SUB ***/

				for(Uint16 i = 0; i < pMap->drones.size(); i++)
				{
					Sprite* droneSprite = (Sprite*)pMap->drones[i]->GetSpritePtr();
					if(subLaser->CheckLaserCollision((Sprite*)pMap->drones[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						// a laser beam hit this drone
						sndUnderWaterExplosion->Play();
						particles->Generate(spark, screen,
											(float)pMap->drones[i]->GetPosition().x+droneSprite->getTileWidth()/2,
											(float)pMap->drones[i]->GetPosition().y+droneSprite->getTileHeight()/2,
											150, 0, 0.02f, 3.0f);

						pMap->drones[i]->Kill();
					}
				}

		/*** AnglerFish VS SUB ***/
				
				for(Uint16 i = 0; i < pMap->anglerfishes.size(); i++)
				{
					Sprite *anglerSprite = (Sprite*)pMap->anglerfishes[i]->GetSpritePtr();
					if(subLaser->CheckLaserCollision((Sprite*)pMap->anglerfishes[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						// a laser beam hit this AnglerFish
						sndUnderWaterExplosion->Play();
						particles->Generate(spark, screen,
											(float)pMap->anglerfishes[i]->GetPosition().x+anglerSprite->getTileWidth()/2,
											(float)pMap->anglerfishes[i]->GetPosition().y+anglerSprite->getTileHeight()/2,
											150, 0, 0.02f, 3.0f);

						pMap->anglerfishes[i]->Kill();
					}						
				}

		/*** eels VS SUB ***/
				
				for(Uint16 i = 0; i < pMap->eels.size(); i++)
				{

					//Sprite* eelSprite = (Sprite*)pMap->eels[i]->GetSpritePtr();
					
					if ( pMap->eels[i]->getCurrentState() == ATTACK)
					{						
						//subDamage += 1;
						submarine->useNitro(1.5);
						sndElectricity->SetVolume(0.05f);
						sndElectricity->Play();
					}

					if(subLaser->CheckLaserCollision((Sprite*)pMap->eels[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						// a laser beam hit this eels
  						sndUnderWaterExplosion->Play();
						particles->Generate(spark, screen,
											(float)pMap->eels[i]->GetPosition().x,
											(float)pMap->eels[i]->GetPosition().y,
											150, 0, 0.02f, 3.0f);

						pMap->eels[i]->Kill();												
						//pMap->removeEelAt(i);
					}								
					
				}

		/*** mines VS SUB ***/

				//for(Uint16 i = 0; i < pMap->mines.size(); i++)
				//{
				//	Sprite *mineSprite = (Sprite*)pMap->mines[i]->GetSpritePtr();	
				//	if(subLaser->CheckLaserCollision((Sprite*)pMap->mines[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
				//	{
				//		// a laser beam hit this eels
				//		sndUnderWaterExplosion->Play();
				//		particles->Generate(spark, screen,
				//							(float)pMap->mines[i]->GetPosition().x+mineSprite->getTileWidth()/2,
				//							(float)pMap->mines[i]->GetPosition().y+mineSprite->getTileHeight()/2,
				//							150, 0, 0.02f, 3.0f);

				//		pMap->mines[i]->Kill();
				//	}								
				//}

				for (Uint16 i = 0; i < pMap->mines.size(); i++)
				{
					//particles->Generate(spark, screen,
					//			(float)pMap->mines[i]->GetPosition().x,
					//			(float)pMap->mines[i]->GetPosition().y,
					//			150, 0, 0.02f, 3.0f);
					int state;
					// checks if laser hits the mine
					if(subLaser->CheckLaserCollision((Sprite*)pMap->mines[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{						
						state = pMap->mines[i]->Update(submarine->getCenterPosition(), frame_incr, true);
					}
					else if (weaponType == 1 && subPulse->CheckPulseCollision((Sprite*)pMap->mines[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						state = pMap->mines[i]->Update(submarine->getCenterPosition(), frame_incr, true);
					}
					else // if not hit by the laser
					{
						state = pMap->mines[i]->Update(submarine->getCenterPosition(), frame_incr, false);
					}

			//		for (Uint16 i = 0; i < pMap->fishes.size(); i++)
			//{			
			//	Sprite *fg =  pMap->GetForeground();
			//	if(weaponType == 1 && subPulse->CheckPulseCollision((Sprite*)pMap->fishes[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
			//	{	
			//		// a laser beam hit this fish
			//		sndUnderWaterExplosion->Play();					
			//		pMap->fishes[i]->Freeze();
			//	}
			//	else
			//	{										
			//		pMap->fishes[i]->Update(fCounter->GetFactor(), frame_incr);
			//	}				
			//}
					
					Sprite *mineSprite = (Sprite*)pMap->mines[i]->GetSpritePtr();
					Vector2D vec = submarine->getCenterPosition() - mineSprite->getCenterPosition();
					double radius = vec.Length();
					switch(state)
					{
						case MINE_DEAD:						
							pMap->mines[i]->Kill();										
							break;
						case MINE_START_EXPLOSION: // explosion started
							//if ( mineSprite->CheckCollision(submarine) )							
							if ( radius < 200 )
							{
								subDamage += 10;								
								//hud->CrackScreen();
							}
							sndUnderWaterExplosion->SetVolume(1.0);
							sndUnderWaterExplosion->Play();	
 							
							break;
						case MINE_EXPLODING: // still exploding							
							//if ( mineSprite->CheckCollision(submarine) )
							/*if ( radius < 200 )
							{
								subDamage += 10;*/
								//hud->CrackScreen();
							//}
							break;
					}					
					
				}

		/*** pirateship VS SUB ***/
				Vector2D contactPoint; 
				for(Uint16 i = 0; i < pMap->pirateships.size(); i++)
				{
					Sprite *pirateSprite = (Sprite*)pMap->pirateships[i]->GetSpritePtr();
					if(subLaser->CheckLaserCollision((Sprite*)pMap->pirateships[i]->GetSpritePtr(), fg->getX(), fg->getY(), &contactPoint) == true)
					{
						// a laser beam hit this eels
						sndUnderWaterExplosion->Play();

						particles->Generate(spark, screen,
											(float)contactPoint.x,
											(float)contactPoint.y,
											(int)((1000-pMap->pirateships[i]->GetHealth())*0.25), 0, 0.02f, 3.0f);

						/*particles->Generate(spark, screen,
											(float)pMap->pirateships[i]->GetPosition().x,
											(float)pMap->pirateships[i]->GetPosition().y,
											(int)((1000-pMap->pirateships[i]->GetHealth())*0.25), 0, 0.02f, 3.0f);*/
						
						pMap->pirateships[i]->DoDamage(50);
						if ( pMap->pirateships[i]->GetHealth() <= 50)
						{
							pMap->pirateships[i]->Kill();
							pirateships_destroyed++;
						}
					}												
				}

		/*		for (Uint16 i = 6; i < pMap->turrets.size(); i++)
				{
					pMap->turrets[i]->SetVisible(false);
				}*/

		/*** stingrays VS SUB ***/
				Sprite *stingraySprite;
				for(Uint16 i = 0; i < pMap->stingrays.size(); i++)
				{
					if(subLaser->CheckLaserCollision((Sprite*)pMap->stingrays[i]->GetSpritePtr(), fg->getX(), fg->getY()) == true)
					{
						// a laser beam hit this stingrays
						sndUnderWaterExplosion->Play();
						particles->Generate(spark, screen,
											(float)pMap->stingrays[i]->GetPosition().x,
											(float)pMap->stingrays[i]->GetPosition().y,
											150, 0, 0.02f, 3.0f);
						pMap->stingrays[i]->Kill();						
					}		
					stingraySprite = (Sprite*) pMap->stingrays[i]->GetSpritePtr();
					if ( stingraySprite->CheckCollision( submarine ) )
					{
						subDamage += 1;
						//sndUnderWaterExplosion->Play();
					}
				}

	/*** COLLECT ITEMS AND CHECK REGIONS ***/

			// pick up any health packs within range
				for (Uint16 i = 0; i < pMap->healthpacks.size(); i++)
				{
					pMap->healthpacks[i]->Update(frame_incr);
					// check sprite collision by pixel
					if(submarine->CheckCollision(pMap->healthpacks[i]) == true)
					{
						// a health pack was collected
						sndItemAcquired->Play();
						submarine->Heal(50);
						hud->FixScreen();
						pMap->healthpacks[i]->visible = false;
					}
				}

			// pick up any ore within range
				for (Uint16 i = 0; i < pMap->ore.size(); i++)
				{
					// check sprite collision by pixel
					if(submarine->CheckCollision(pMap->ore[i]) == true)
					{
						// a health pack was collected
						sndItemAcquired->Play();
						ore_collected++;
						hud->AddOre();
						pMap->ore[i]->visible = false;
					}
				}

			// pick up any crystal within range
				for (Uint16 i = 0; i < pMap->crystals.size(); i++)
				{
					// check sprite collision by pixel
					if(submarine->CheckCollision(pMap->crystals[i]) == true)
					{
						// a health pack was collected
						sndItemAcquired->Play();
						crystals_collected++;
						hud->AddCrystal();
						pMap->crystals[i]->visible = false;
					}
				}		

				// check if the sub is at a laserdrills
			for(Uint16 i = 0; i < pMap->laserdrills.size(); i++)
			{
				// check sprite collision by pixel
					if(submarine->CheckCollision(pMap->laserdrills[i]) == true)
					{
						// a health pack was collected
						sndItemAcquired->Play();
						laserdrills_collected++;
						hud->AddLaserDrill();
						pMap->laserdrills[i]->visible = false;
					}

				//if(submarine->CheckLaserCollision((Sprite*)pMap->laserdrills[i], fg->getX(), fg->getY()) == true)
				//{
				//	// a laser beam hit this laserdrills
				//	sndUnderWaterExplosion->Play();
				//	particles->Generate(spark, screen,
				//						(float)pMap->laserdrills[i]->getWorldPosition().getX(),
				//						(float)pMap->laserdrills[i]->getWorldPosition().getY(),
				//						150, 0, 0.02f, 3.0f);
				//	if  ( pMap->laserdrills[i]->visible )
				//	{
				//		laserdrills_collected++;		
				//		hud->AddLaserDrill();
				//		pMap->laserdrills[i]->visible = false;
				//	}
				//}								
			}	

			// check if the sub reached any regions			
			for(Uint16 i = 0; i < pMap->mapregions.size(); i++)
			{
				if(pMap->mapregions[i]->valid == true)
				{
					Vector2D vec = pMap->mapregions[i]->center - subMotion->GetSubPosition();
					if ( vec.Length() < pMap->mapregions[i]->radius )
					{
						mapregions_reached++;
						pMap->mapregions[i]->valid = false;
					}
				}
			}				
		

			// check if the sub destroys a generator
			for(Uint16 i = 0; i < pMap->generators.size(); i++)
			{
				if(subLaser->CheckLaserCollision((Sprite*)pMap->generators[i], fg->getX(), fg->getY()) == true)
				{
					// a laser beam hit this generators
					sndUnderWaterExplosion->Play();
					particles->Generate(spark, screen,
										(float)pMap->generators[i]->getWorldPosition().getX(),
										(float)pMap->generators[i]->getWorldPosition().getY(),
										150, 0, 0.02f, 3.0f);
					// make sure it doesn't add more than once for every frame its destroying 
					if ( pMap->generators[i]->visible ) 
					{
						generators_destroyed++;		
						hud->AddGenerator();
						pMap->generators[i]->visible = false;
					}
				}								
			}			

			// check if the sub is at a campaignsigns
			for(Uint16 i = 0; i < pMap->campaignsigns.size(); i++)
			{
				if(subLaser->CheckLaserCollision((Sprite*)pMap->campaignsigns[i], fg->getX(), fg->getY()) == true)
				{
					// a laser beam hit this campaign sign
					sndUnderWaterExplosion->Play();
					particles->Generate(spark, screen,
										(float)pMap->campaignsigns[i]->getWorldPosition().getX(),
										(float)pMap->campaignsigns[i]->getWorldPosition().getY(),
										150, 0, 0.02f, 3.0f);
					// make sure it doesn't add more than once for every frame its colliding 
					if ( pMap->campaignsigns[i]->visible ) 
					{
						hud->AddCampaignSign();
						campaignsigns_destroyed++;
						pMap->campaignsigns[i]->visible = false;
					}
				}								
			}	

			// check if the sub is at a civilian
			for (Uint16 i = 0; i < pMap->civilians.size(); i++)
			{				
				pMap->civilians[i]->Update(frame_incr);
				// check sprite collision by pixel
				if(submarine->CheckCollision(pMap->civilians[i]) == true)
				{				
					sndItemAcquired->Play();
					// make sure it doesn't add more than once for every frame its colliding 
					if ( pMap->civilians[i]->visible ) 
					{
						hud->AddCivilian();
						civilians_collected++;					
						pMap->civilians[i]->visible = false;
					}
				}
			}			

			// pick up any specimens within range
				for (Uint16 i = 0; i < pMap->fishes.size(); i++)
				{
					// check sprite collision by pixel
					if(submarine->CheckCollision((Sprite*)pMap->fishes[i]->GetSpritePtr()) == true)
					{
						// a health pack was collected
						sndItemAcquired->Play();
						fish_collected++;
						hud->AddFish();
						pMap->fishes[i]->SetVisible(false);
					}
				}

	/*** CALCULATE HITS AND HEALTH ***/

				// get the old health of the submarine
				int oldHealth = submarine->GetHealth();

				// deal all the accumulated damage to the sub
				submarine->DoDamage(subDamage);

				// get new health
				int newHealth = submarine->GetHealth();

				// if there was enough of a change in health, crack the screen
				if((newHealth - (newHealth % 10)) < (oldHealth - (oldHealth % 10)))
				{
					hud->CrackScreen();
					sndGlassBreak->Play();
				}

				if(submarine->IsDead() == true)
				{
					Vector2D subPos = subMotion->GetSubPosition();
					explosion->setPosition((int)subPos.x + fg->getX() - (explosion->getTileWidth() / 2),
										   (int)subPos.y + fg->getY() - (explosion->getTileHeight() / 2));
					
					sndUnderWaterExplosion->Play();
				}
				else if ( LevelComplete() == true)
				{
					ret = GR_WIN;
					gameDone = true;
				}
			}
			else		/*** SUB IS DEAD ***/
			{
  				if(explosion->getCurrentFrame() >= 47)
				{
					int res = 0;

					// create the death menu
					deathMenu = new SDLMenu;
					if(deathMenu->LoadBackground("Images/Menus/SC_MNU_GameBakcground.png") != 0)
						res = GR_ERROR;
					if(deathMenu->AddButton("Images/Menus/SC_BTN_RESTART_COLD.png", "Images/Menus/SC_BTN_RESTART_HOT.png", 135, 97, GR_RESTART) != 0)
						res = GR_ERROR;
					if(deathMenu->AddButton("Images/Menus/SC_BTN_MAINMENU_COLD.png", "Images/Menus/SC_BTN_MAINMENU_HOT.png", 116, 259, GR_EXIT) != 0)
						res = GR_ERROR;
					if(deathMenu->AddButton("Images/Menus/SC_BTN_EXIT_COLD.png", "Images/Menus/SC_BTN_EXIT_HOT.png", 97, 441, GR_EXITGAME) != 0)
						res = GR_ERROR;

					if(res == 0)
					{
						// sub is dead, exit to main menu
						int id = deathMenu->Run(screen, true, false, false);
					
						switch(id)
						{
							case GR_RESTART:
								ret = GR_RESTART;
								break;
							case GR_EXIT:
								ret = GR_EXIT;
								break;
							case GR_EXITGAME:
								ret = GR_EXITGAME;
								break;
							case -1:
							default:
								ret = GR_EXIT;
								// don't do anything. Just resume the game.
								break;
						}
					}

					delete deathMenu;

					gameDone = true;
				}
				else
				{
					/// play sub death animation while checking for animation end.
					explosion->Animate(0, 47, frame_incr, false);
				}
			}

/*** END SUB STATE MACHINE ***/
/*****************************/


/*** DRAW EVERYTHING ***/
			Draw(screen);

			// for managing framerate
			fCounter->RecalcFramerate();

			
			if ( !chatDone )
			{
				chatSystem->Run(screen,true,true,false);
				chatDone = true;
			}								

		} // end game done
	}

/*** CLEANUP ***/

	UnloadAudio();
	UnloadSprites();
	
	if(submarine != NULL) delete submarine;
	if(subMotion != NULL) delete subMotion;
	if(fCounter != NULL) delete fCounter;
	if(hud != NULL) delete hud;
	if (miniMapMenu!=NULL) delete miniMapMenu;
	if (chatSystem!=NULL) delete chatSystem;

	submarine = NULL;
	subMotion = NULL;
	pMap = NULL;
	fCounter = NULL;
	pauseMenu = NULL;
	deathMenu = NULL;
	hud = NULL;		
	miniMapMenu = NULL;
	chatSystem = NULL;

	return ret;
}

void SubCoreGame::Draw(SDL_Surface *screen)
{

/*** draw the map ***/

	// draw the map's background
	pMap->GetBackground()->Draw(screen);

	// draw the map's foreground
	int fg_x =-subMotion->GetSubXPosition() + (screen->w / 2);
	int fg_y =-subMotion->GetSubYPosition() + (screen->h / 2);
	
	pMap->GetMidground()->setPosition(fg_x, fg_y);
	pMap->GetMidground()->Draw(screen);

	// if submarine is not dead
	if(submarine->IsDead() == false)
	{
	/*** draw weapons fire ***/

		// draw the sub's laser beam
		if(weaponType == 2)
		{
			subLaser->Draw(screen, fg_x, fg_y);
		}
		if(weaponType == 1)
		{
			subPulse->Draw(screen, fg_x, fg_y);
		}

	/*** draw player ***/

		//if ( submarine->GetNitro() > 500  && submarine->speedBurst == true)								
		//{
		//	// draw the ghost submarine to show increased speed
		//	submarine->DrawGhost(screen, subMotion->getVelocity());
		//}
		//else
		//{
		//	// draw the submarine
		//	submarine->Draw(screen);
		//}
	}
	//else
	//{
	//	explosion->Draw(screen);
	//}

	// draw the current particles under the foreground
	/** draw all hazards ***/
	for(Uint16 i = 0; i < pMap->currents.size(); i++)
	{
		pMap->currents[i]->Draw(fg_x, fg_y);
	}
	// draw the ore under the foreground
	for(Uint32 i = 0; i < pMap->ore.size(); i++)
	{
		pMap->ore[i]->Draw(screen, fg_x, fg_y);
	}
	// draw the crystals under the foreground
	for(Uint32 i = 0; i < pMap->crystals.size(); i++)
	{
		pMap->crystals[i]->Draw(screen, fg_x, fg_y);
	}
	pMap->GetForeground()->setPosition(fg_x, fg_y);

	// angler fishes hide behind
	for(Uint32 i = 0; i < pMap->anglerfishes.size(); i++)
	{
		pMap->anglerfishes[i]->Draw(screen, fg_x, fg_y);
	}

	// draw the foreground
	pMap->GetForeground()->Draw(screen);

/*** draw all level items ***/

	for(Uint32 i = 0; i < pMap->healthpacks.size(); i++)
	{
		pMap->healthpacks[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->campaignsigns.size(); i++)
	{
		pMap->campaignsigns[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->generators.size(); i++)
	{
		pMap->generators[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->civilians.size(); i++)
	{
		pMap->civilians[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->laserdrills.size(); i++)
	{
		pMap->laserdrills[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->electricsurges.size(); i++)
	{
		pMap->electricsurges[i]->Draw(screen, fg_x, fg_y);
	}

/*** draw all enemies ***/
	for(Uint32 i = 0; i < pMap->turrets.size(); i++)
	{
		pMap->turrets[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->fishes.size(); i++)
	{
		pMap->fishes[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->drones.size(); i++)
	{
		pMap->drones[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->eels.size(); i++)
	{
		pMap->eels[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->mines.size(); i++)
	{
		pMap->mines[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->stingrays.size(); i++)
	{
		pMap->stingrays[i]->Draw(screen, fg_x, fg_y);
	}

	for(Uint32 i = 0; i < pMap->pirateships.size(); i++)
	{
		pMap->pirateships[i]->Draw(screen, fg_x, fg_y);
	}
	
	if (submarine->IsDead() == false)
	{
		if ( submarine->GetNitro() > 500  && submarine->speedBurst == true)								
		{
			// draw the ghost submarine to show increased speed
			submarine->DrawGhost(screen, subMotion->getVelocity());
		}
		else
		{
			// draw the submarine
			submarine->Draw(screen);
		}
	}
	else
	{
		explosion->Draw(screen);
	}
/*** draw effects ***/

	// draw the particles in screen space
	particles->Draw(fg_x, fg_y);
	submarine->DrawNitroBar(screen);
		// Draw sub
	powerBar->Draw(screen);
/*** draw HUD ***/

	// draw the heads up display
	hud->Draw();

/*** refresh the screen ***/

	// refresh the screen
	SDL_Flip(screen);
}

int SubCoreGame::LoadSprites()
{
	int ret = 0;

	// the sub's primary weapon starts with 50 laser beams and does 20 damage
	subLaser = new Weapon(50, 20, "Images/SC_SPRITE_Laser-01.png");
	subPulse = new Pulse(50, 0, "Images/SC_ART_SonicBoom.png");
	
	
//	plasmaBall = new Weapon(50, 20, "Images/SC_SPRITE_Laser-01.png");

	// initialize the particle system for the game
	particles = new ParticleSystem(1000, 0);

	// these rocks spawn when the sub hits the wall
	rock1 = new Sprite("Images/rock.png", 0, 0);
	rock2 = new Sprite("Images/rock2.png", 0, 0);
	rock3 = new Sprite("Images/rock3.png", 0, 0);
	spark = new Sprite("Images/spark.png", 0, 0);
	bubble = new Sprite("Images/bubble.png", 0, 0);
	explosion = new Sprite("Images/SC_SPRITE_SubExplosion.png", 0, 0, 240, 240, 1, 48);
	powerBar = new Sprite("Images/SC_ART_HudPowerBar.png", 563, 1);
	/*std::stringstream value[8];
	
	for (int i = 0; i < 8; i++ )
	{
		value[i] << "Images/mission1/SC_ART_ChatPannel" << i+1 <<  "_SRC.png";	
		mission1ChatPanels[i] = new Sprite(value[i].str().c_str(), 0, 0);				
	}	*/
	
	return ret;
}

void SubCoreGame::UnloadSprites()
{
	if(particles != NULL) delete particles;
		particles = NULL;	

	if(subLaser != NULL) delete subLaser;
		subLaser = NULL;
	if(subPulse != NULL) delete subPulse;
		subLaser = NULL;

	if(rock1 != NULL) delete rock1;
	if(rock2 != NULL) delete rock2;
	if(rock3 != NULL) delete rock3;
	if(spark != NULL) delete spark;
	if(bubble != NULL) delete bubble;
	if(explosion != NULL) delete explosion;
	if(powerBar !=NULL) delete powerBar;

	rock1 = NULL;
	rock2 = NULL;
	rock3 = NULL;
	spark = NULL;
	bubble = NULL;
	explosion = NULL;
	powerBar = NULL;
		
}

int SubCoreGame::LoadAudio()
{
	int ret = 0;

	// load game music and sound	
	if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) == 0)
	{
		Mix_AllocateChannels(500);
		music = new SDLMusic;

		if (pMap->getLevel() == LEVEL_1)			
		{
			const char *fn_music = "Sounds/Deepsville_TNL_FNL2.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}
		else if (pMap->getLevel() == LEVEL_2)
		{			
			const char *fn_music = "Sounds/SC_AUD_TNL_UnderReef.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}		
		else if (pMap->getLevel() == LEVEL_3)
		{
			const char *fn_music = "Sounds/Shadowreef_TNL_FNL.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}
		else if (pMap->getLevel() == LEVEL_4)
		{
			const char *fn_music = "Sounds/SC_AUD_TNL_DeepCave.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}
		else if (pMap->getLevel() == LEVEL_5)
		{
			const char *fn_music = "Sounds/ProcessingFacility_TNL_FNL.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}
		else if (pMap->getLevel() == LEVEL_6)
		{
			const char *fn_music = "Sounds/CoreShaft_TNL_FNL.mp3";
			if(music->Create(fn_music) != 0)
			{
				fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
				ret = -1;
			}
		}

		sndCollect = new SDLSound;
		const char *fn_collect = "Sounds/SC_SFX_Coin.wav";
		if(sndCollect->Create(fn_collect) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_collect, Mix_GetError());
			ret = -1;
		}

		sndCollide = new SDLSound;
		const char *fn_collide = "Sounds/SC_AUD_Impact.wav";
		if(sndCollide->Create(fn_collide) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_collide, Mix_GetError());
			ret = -1;
		}
		
		sndLaser = new SDLSound;
		const char *fn_laser = "Sounds/laser.wav";
		if(sndLaser->Create(fn_laser, 0.7f) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_laser, Mix_GetError());
			ret = -1;
		}

		sndPulse = new SDLSound;
		const char *fn_pulse = "Sounds/SC_AUD_SonicCannon.wav";
		if(sndPulse->Create(fn_pulse, 0.7f) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_pulse, Mix_GetError());
			ret = -1;
		}

		sndPlasma = new SDLSound;
		const char *fn_plasma_ball = "Sounds/SC_AUDIO_Laser_CPollard_FNL.wav";
		if(sndPlasma->Create(fn_plasma_ball) != 0)
		{
			fprintf(stderr, "Could not load sund file \"%s\": %s\n", fn_plasma_ball, Mix_GetError());
			ret = -1;
		}
		
		sndItemAcquired = new SDLSound;
		const char *fn_heal = "Sounds/SC_AUD_ItemAcquired.wav";
		if(sndItemAcquired->Create(fn_heal) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_heal, Mix_GetError());
			ret = -1;
		}

		sndSonar = new SDLSound;
		const char *fn_sonar = "Sounds/SC_SFX_SONAR.wav";
		if(sndSonar->Create(fn_sonar) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_sonar, Mix_GetError());
			ret = -1;
		}	

		sndUnderWaterExplosion = new SDLSound;
		const char *fn_underwaterExplosion = "Sounds/SC_AUD_SFX_UnderwaterExplosion_16bit.wav";
		if(sndUnderWaterExplosion->Create(fn_underwaterExplosion) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_underwaterExplosion, Mix_GetError());
			ret = -1;
		}

		sndGlassBreak = new SDLSound;
		const char *fn_glassBreak = "Sounds/SC_AUD_GlassBreak.wav";
		if(sndGlassBreak->Create(fn_glassBreak) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_glassBreak, Mix_GetError());
			ret = -1;
		}

		sndBoost = new SDLSound;
		const char *fn_boost = "Sounds/SC_AUD_Boost.wav";
		if(sndBoost->Create(fn_boost) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_boost, Mix_GetError());
			ret = -1;
		}

		sndRocksFalling = new SDLSound;
		const char *fn_rocksFalling = "Sounds/SC_AUD_RocksFalling.wav";
		if(sndRocksFalling->Create(fn_rocksFalling) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_rocksFalling, Mix_GetError());
			ret = -1;
		}

		sndCurrents = new SDLSound;
		const char *fn_Currents = "Sounds/SC_AUD_Bubblevent.wav";
		if(sndCurrents->Create(fn_Currents) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_Currents, Mix_GetError());
			ret = -1;
		}

		sndElectricity = new SDLSound;
		const char *fn_Electricity = "Sounds/SC_AUD_Electricity.wav";
		if(sndElectricity->Create(fn_Electricity) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_Electricity, Mix_GetError());
			ret = -1;
		}

		sndPirateShipEngine = new SDLSound;
		const char *fn_engine = "Sounds/SC_AUD_PirateShipEngine.wav";
		if(sndPirateShipEngine->Create(fn_engine) != 0)
		{
			fprintf(stderr, "Could not load sound file \"%s\": %s\n", fn_engine, Mix_GetError());
			ret = -1;
		}
	}
	else
	{
		ret = -1;
		fprintf(stderr, "Unable to initialize audio: %s\n", Mix_GetError());
	}
	
	if(ret != 0)
	{
		//clean up if audio didn't load properly
		UnloadAudio();
	}

	return ret;
}

void SubCoreGame::UnloadAudio()
{
	if(music != NULL)
	{
		delete music;
		music = NULL;
	}

	if(sndCollect != NULL)
	{
		delete sndCollect;
		sndCollect = NULL;
	}

	if(sndCollide != NULL)
	{
		delete sndCollide;
		sndCollide = NULL;
	}
	
	if(sndLaser != NULL)
	{
		delete sndLaser;
		sndLaser = NULL;
	}

	if(sndPlasma != NULL)
	{
		delete sndPlasma;
		sndPlasma = NULL;
	}

	if(sndItemAcquired != NULL)
	{
		delete sndItemAcquired;
		sndItemAcquired = NULL;
	}

	if(sndSonar != NULL)
	{
		delete sndSonar;
		sndSonar = NULL;
	}

	if(sndUnderWaterExplosion != NULL)
	{
		delete sndUnderWaterExplosion;
		sndUnderWaterExplosion = NULL;
	}
	
	if(sndPulse != NULL)
	{
		delete sndPulse;
		sndPulse = NULL; 
	}

	if(sndGlassBreak != NULL)
	{
		delete sndGlassBreak;
		sndGlassBreak = NULL;
	}
	
	if (sndElectricity != NULL)
	{
		delete sndElectricity;
		sndElectricity = NULL;
	}

	if (sndBoost != NULL)
	{
		delete sndBoost;
		sndBoost = NULL;
	}	

	if (sndCurrents != NULL)
	{
		delete sndCurrents;
		sndCurrents = NULL;
	}

	if (sndPirateShipEngine != NULL)
	{
		delete sndPirateShipEngine;
		sndPirateShipEngine = NULL;
	}
	
	if (sndRocksFalling != NULL)
	{
		delete sndRocksFalling;
		sndRocksFalling = NULL;
	}

	/* always do this last because it will de-initialize the
	   audio and the other sdl audio functions will fail. */	
	Mix_CloseAudio();
}

bool SubCoreGame::LevelComplete()
{
	return (ore_collected == pMap->ore.size()
	&& crystals_collected == pMap->crystals.size()
	&& fish_collected == pMap->fishes.size()
	&& civilians_collected == pMap->civilians.size()
	&& laserdrills_collected == pMap->laserdrills.size()
	&& campaignsigns_destroyed == pMap->campaignsigns.size()
	&& pirateships_destroyed == pMap->pirateships.size()
	&& generators_destroyed == pMap->generators.size()
	&& mapregions_reached == pMap->mapregions.size());
}