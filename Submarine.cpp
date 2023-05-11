#include "Submarine.h"
using namespace std;
// reference table for the angle of the sub sprite
// see laser_indices.jpg and SC_SPRITE_SubTurns.png for reference
//Uint16 spriteAngleTable[13][16] =
//{
//	{90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90, 90},
//	{105, 105, 105, 105, 75, 75, 75, 75, 75, 75, 75, 75, 105, 105, 105, 105},
//	{120, 120, 120, 120, 60, 60, 60, 60, 60, 60, 60, 60, 120, 120, 120, 120},
//	{135, 135, 135, 135, 45, 45, 45, 45, 45, 45, 45, 45, 135, 135, 135, 135},
//	{150, 150, 150, 150, 30, 30, 30, 30, 30, 30, 30, 30, 150, 150, 150, 150},
//	{165, 165, 165, 165, 15, 15, 15, 15, 15, 15, 15, 15, 165, 165, 165, 165},
//	{180, 180, 180, 180, 0, 0, 0, 0, 0, 0, 0, 0, 180, 180, 180, 180},
//	{195, 195, 195, 195, 345, 345, 345, 345, 345, 345, 345, 345, 195, 195, 195, 195},
//	{210, 210, 210, 210, 330, 330, 330, 330, 330, 330, 330, 330, 210, 210, 210, 210},
//	{225, 225, 225, 225, 315, 315, 315, 315, 315, 315, 315, 315, 225, 225, 225, 225},
//	{240, 240, 240, 240, 300, 300, 300, 300, 300, 300, 300, 300, 240, 240, 240, 240},
//	{255, 255, 255, 255, 285, 285, 285, 285, 285, 285, 285, 285, 255, 255, 255, 255},
//	{270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270}
//};

Uint16 spriteAngleTable[15][15] =
{
	{135, 135, 120, 120, 105, 105, 90, 90, 90, 75, 75, 60, 60, 45, 45},
	{135, 135, 135, 120, 120, 105, 105, 90, 75, 75, 60, 60, 45, 45, 45},
	{150, 135, 135, 120, 120, 105, 105, 90, 90, 75, 75, 60, 45, 45, 30},
	{150, 150, 150, 135, 120, 105, 90, 90, 90, 75, 60, 45, 30, 30, 30},
	{165, 150, 150, 150, 135, 120, 105, 90, 75, 60, 45, 30, 15, 30, 15},
	{165, 165, 165, 165, 150, 135, 105, 90, 75, 45, 30, 15, 15, 15, 15},
	{180, 165, 165, 180, 165, 165, 135, 90, 45, 15, 15, 0, 0, 15, 0},
	{180, 180, 180, 180, 180, 180, 180, 270, 0, 0, 0, 0, 0, 0, 0},
	{180, 195, 195, 195, 195, 195, 225, 270, 315, 345, 345, 0, 0, 345, 0},
	{195, 195, 195, 195, 210, 225, 255, 270, 285, 315, 330, 345, 345, 345, 345},
	{195, 210, 195, 210, 225, 240, 255, 270, 285, 300, 315, 330, 345, 330, 345},
	{210, 210, 210, 225, 240, 255, 270, 270, 270, 285, 300, 315, 330, 330, 330},
	{210, 225, 225, 240, 255, 255, 270, 270, 270, 285, 285, 300, 315, 315, 330},
	{225, 225, 240, 240, 255, 255, 270, 270, 270, 285, 285, 300, 300, 315, 315},
	{225, 225, 240, 240, 255, 255, 270, 270, 270, 285, 285, 300, 300, 315, 315}
};

// direction of the flashlight relative to sub sprite frame
Uint16 flashLightTable[15][15] =
{
	/*{2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
	{2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0},
	{2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0},
	{2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 2, 1, 4, 1, 0, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 2, 4, 4, 4, 0, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 4, 4, 4, 4, 4, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 2, 4, 4, 4, 0, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 2, 3, 4, 3, 0, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0},
	{2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0},
	{2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0},
	{2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0},
	{2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0}*/

	{135, 135, 120, 120, 105, 105, 90, 90, 90, 075, 075, 060, 060, 045, 045},
	{135, 135, 135, 120, 120, 105, 105, 90, 075, 075, 060, 060, 045, 045, 045},
	{150, 135, 135, 120, 120, 105, 105, 90, 90, 075, 075, 060, 045, 045, 030},
	{150, 150, 150, 135, 120, 105, 90, 90, 90, 075, 060, 045, 030, 030, 030},
	{165, 150, 150, 150, 135, 120, 105, 90, 075, 060, 045, 030, 015, 030, 015},
	{165, 165, 165, 165, 150, 135, 105, 90, 075, 045, 030, 015, 015, 015, 015},
	{180, 165, 165, 180, 165, 165, 135, 90, 045, 015, 015, 000, 000, 015, 000},
	{180, 180, 180, 180, 180, 180, 180, 270, 000, 000, 000, 000, 000, 000, 000},
	{180, 195, 195, 195, 195, 195, 225, 270, 315, 345, 345, 000, 000, 345, 000},
	{195, 195, 195, 195, 210, 225, 255, 270, 285, 315, 330, 345, 345, 345, 345},
	{195, 210, 195, 210, 225, 240, 255, 270, 285, 300, 315, 330, 345, 330, 345},
	{210, 210, 210, 225, 240, 255, 270, 270, 270, 285, 300, 315, 330, 330, 330},
	{210, 225, 225, 240, 255, 255, 270, 270, 270, 285, 285, 300, 315, 315, 330},
	{225, 225, 240, 240, 255, 255, 270, 270, 270, 285, 285, 300, 300, 315, 315},
	{225, 225, 240, 240, 255, 255, 270, 270, 270, 285, 285, 300, 300, 315, 315}
};

Submarine::Submarine()
{
	flash000 =  NULL;
	flash015 = NULL;
	flash030 = NULL;
	flash045 = NULL;
	flash060 = NULL;
	flash075 = NULL;
	flash090 = NULL;
	flash105 = NULL;
	flash120 = NULL;
	flash135 = NULL;
	flash150 = NULL;
	flash165 = NULL;
	flash180 = NULL;
	flash195 = NULL;
	flash210 = NULL;
	flash225 = NULL;
	flash240 = NULL;
	flash255 = NULL;
	flash270 = NULL;
	flash285 = NULL;
	flash300 = NULL;
	flash315 = NULL;
	flash330 = NULL;
	flash345 = NULL;
	nitro = 1000;
	health = 100;
}

Submarine::Submarine(char* spritesheet)
{
	flash000 =  NULL;
	flash015 = NULL;
	flash030 = NULL;
	flash045 = NULL;
	flash060 = NULL;
	flash075 = NULL;
	flash090 = NULL;
	flash105 = NULL;
	flash120 = NULL;
	flash135 = NULL;
	flash150 = NULL;
	flash165 = NULL;
	flash180 = NULL;
	flash195 = NULL;
	flash210 = NULL;
	flash225 = NULL;
	flash240 = NULL;
	flash255 = NULL;
	flash270 = NULL;
	flash285 = NULL;
	flash300 = NULL;
	flash315 = NULL;
	flash330 = NULL;
	flash345 = NULL;

	health = 100;   /////////////////////////////////////////////////////////////////////////
	nitro = 1000;
	if (Init(spritesheet))
	{
		fprintf(stderr, "Unable load Submarine Spritesheet: %s\n", SDL_GetError());
	}
}

Submarine::~Submarine()
{
	if(flash000 !=  NULL) delete flash000;
	if(flash015 !=  NULL) delete flash015;
	if(flash030 !=  NULL) delete flash030;
	if(flash045 !=  NULL) delete flash045;
	if(flash060 !=  NULL) delete flash060;
	if(flash075 !=  NULL) delete flash075;
	if(flash090 !=  NULL) delete flash090;
	if(flash105 !=  NULL) delete flash105;
	if(flash120 !=  NULL) delete flash120;
	if(flash135 !=  NULL) delete flash135;
	if(flash150 !=  NULL) delete flash150;
	if(flash165 !=  NULL) delete flash165;
	if(flash180 !=  NULL) delete flash180;
	if(flash195 !=  NULL) delete flash195;
	if(flash210 !=  NULL) delete flash210;
	if(flash225 !=  NULL) delete flash225;
	if(flash240 !=  NULL) delete flash240;
	if(flash255 !=  NULL) delete flash255;
	if(flash270 !=  NULL) delete flash270;
	if(flash285 !=  NULL) delete flash285;
	if(flash300 !=  NULL) delete flash300;
	if(flash315 !=  NULL) delete flash315;
	if(flash330 !=  NULL) delete flash330;
	if(flash345 !=  NULL) delete flash345;

}

int Submarine::Init(char* spritesheet)
{
	int success;
	
	flash000 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_000.png", 0, 0);
	flash015 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_015.png", 0, 0);
	flash030 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_030.png", 0, 0);
	flash045 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_045.png", 0, 0);
	flash060 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_060.png", 0, 0);
	flash075 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_075.png", 0, 0);
	flash090 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_090.png", 0, 0);
	flash105 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_105.png", 0, 0);
	flash120 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_120.png", 0, 0);
	flash135 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_135.png", 0, 0);
	flash150 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_150.png", 0, 0);
	flash165 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_165.png", 0, 0);
	flash180 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_180.png", 0, 0);
	flash195 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_195.png", 0, 0);
	flash210 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_210.png", 0, 0);
	flash225 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_225.png", 0, 0);
	flash240 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_240.png", 0, 0);
	flash255 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_255.png", 0, 0);
	flash270 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_270.png", 0, 0);
	flash285 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_285.png", 0, 0);
	flash300 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_300.png", 0, 0);
	flash315 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_315.png", 0, 0);
	flash330 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_330.png", 0, 0);
	flash345 = new Sprite("Images/FlashLight/SC_SPRITE_FlashLight_345.png", 0, 0);

	success = Sprite::Init(spritesheet, 0, 0, 120, 120, 15, 15);

	Sprite::setRow(7);
	Sprite::setCurrentFrame(14);

	return success;
}

void Submarine::Draw( SDL_Surface *dest_surf)
{	
	Sprite::Draw(dest_surf);

	flash000->Draw(dest_surf);
	flash015->Draw(dest_surf);
	flash030->Draw(dest_surf);
	flash045->Draw(dest_surf);
	flash060->Draw(dest_surf);
	flash075->Draw(dest_surf);
	flash090->Draw(dest_surf);
	flash105->Draw(dest_surf);
	flash120->Draw(dest_surf);
	flash135->Draw(dest_surf);
	flash150->Draw(dest_surf);
	flash165->Draw(dest_surf);
	flash180->Draw(dest_surf);
	flash195->Draw(dest_surf);
	flash210->Draw(dest_surf);
	flash225->Draw(dest_surf);
	flash240->Draw(dest_surf);
	flash255->Draw(dest_surf);
	flash270->Draw(dest_surf);
	flash285->Draw(dest_surf);
	flash300->Draw(dest_surf);
	flash315->Draw(dest_surf);
	flash330->Draw(dest_surf);
	flash345->Draw(dest_surf);
}
void Submarine::DrawGhost( SDL_Surface *dest_surf, Vector2D velocity)
{	
	int oldX = getX();
	int oldY = getY();
	double x;
	double y;
	double len = 3.0;

	int alpha = 55;

	for (double i = 0.0; i < 4.0; i++, alpha += 50)
	{
		x = (double)oldX + velocity.getX() * i * len;
		y = (double)oldY + velocity.getY() * i * len;

		setPosition((int)x, (int)y);
		Sprite::DrawAlphaPNG(dest_surf, alpha, 254);
	}

	setPosition(oldX, oldY);
	
	flash000->Draw(dest_surf);
	flash015->Draw(dest_surf);
	flash030->Draw(dest_surf);
	flash045->Draw(dest_surf);
	flash060->Draw(dest_surf);
	flash075->Draw(dest_surf);
	flash090->Draw(dest_surf);
	flash105->Draw(dest_surf);
	flash120->Draw(dest_surf);
	flash135->Draw(dest_surf);
	flash150->Draw(dest_surf);
	flash165->Draw(dest_surf);
	flash180->Draw(dest_surf);
	flash195->Draw(dest_surf);
	flash210->Draw(dest_surf);
	flash225->Draw(dest_surf);
	flash240->Draw(dest_surf);
	flash255->Draw(dest_surf);
	flash270->Draw(dest_surf);
	flash285->Draw(dest_surf);
	flash300->Draw(dest_surf);
	flash315->Draw(dest_surf);
	flash330->Draw(dest_surf);
	flash345->Draw(dest_surf);

}

bool Submarine::DoDamage(int hp)
{
	health -= hp;
	
	if(health < 0) health = 0;
	cout << health << endl;
	return (health == 0);
}

int Submarine::Heal(int hp)
{
	health += hp;
	
	if(health > 100) health = 100;
	return health;
}

int Submarine::GetHealth()
{
	return health;
}

bool Submarine::IsDead()
{
	if(health <= 0)
		return true;
	return false;
}

Vector2D Submarine::GetSpriteDirection()
{
	Vector2D direction;

	Uint16 row = getRow();
	Uint16 frame = getCurrentFrame();

	double angle = RADIANS(spriteAngleTable[row][frame]);

	direction.x = cos(angle);
	direction.y = -sin(angle); // reverse to screen space

	return direction;
}

void Submarine::AnimateToDirection(Vector2D D, Uint16 num_frames)
{
	int currentFrame;
	int currentRow;

	for(int i = 0; i < num_frames; i++)
	{
		currentRow = (int)getRow();
		currentFrame = (int)getCurrentFrame();

		// single key presses
		if(D.x < 0)
		{
			if(currentFrame > 0) setCurrentFrame(currentFrame - 1);
			if(D.y == 0)
			{
				if(currentRow > 7) setRow(currentRow - 1);
				if(currentRow < 7) setRow(currentRow + 1);
			}
			else if(D.y < 0)
			{
				if(currentRow > 0) setRow(currentRow - 1);
			}
			else if(D.y > 0)
			{
				if(currentRow < 14) setRow(currentRow + 1);
			}
		}

		if(D.x > 0)
		{
			if(currentFrame < 14) setCurrentFrame(currentFrame + 1);
			if(D.y == 0)
			{
				if(currentRow > 7) setRow(currentRow - 1);
				if(currentRow < 7) setRow(currentRow + 1);
			}
			else if(D.y < 0)
			{
				if(currentRow > 0) setRow(currentRow - 1);
			}
			else if(D.y > 0)
			{
				if(currentRow < 14) setRow(currentRow + 1);
			}
		}

		if(D.y < 0)
		{
			if(currentRow > 0) setRow(currentRow - 1);
			if(D.x == 0)
			{
				if(currentFrame > 7) setCurrentFrame(currentFrame - 1);
				if(currentFrame < 7) setCurrentFrame(currentFrame + 1);
			}
			else if(D.x < 0)
			{
				if(currentFrame > 0) setCurrentFrame(currentFrame - 1);
			}
			else if(D.x > 0)
			{
				if(currentFrame < 14) setCurrentFrame(currentFrame + 1);
			}
		}

		if(D.y > 0)
		{
			if(currentRow < 14) setRow(currentRow + 1);
			if(D.x == 0)
			{
				if(currentFrame > 7) setCurrentFrame(currentFrame - 1);
				if(currentFrame < 7) setCurrentFrame(currentFrame + 1);
			}
			else if(D.x < 0)
			{
				if(currentFrame > 0) setCurrentFrame(currentFrame - 1);
			}
			else if(D.x > 0)
			{
				if(currentFrame < 14) setCurrentFrame(currentFrame + 1);
			}
		}
	}

	// get the current frame one more time and set the correct flashlight image for this frame
	currentRow = (int)getRow();
	currentFrame = (int)getCurrentFrame();
	int flashLightDir = flashLightTable[currentRow][currentFrame];

	flash000->visible = (flashLightDir == 000);
	flash015->visible = (flashLightDir == 015);
	flash030->visible = (flashLightDir == 030);
	flash045->visible = (flashLightDir == 045);
	flash060->visible = (flashLightDir == 060);
	flash075->visible = (flashLightDir == 075);
	flash090->visible = (flashLightDir == 90);
	flash105->visible = (flashLightDir == 105);
	flash120->visible = (flashLightDir == 120);
	flash135->visible = (flashLightDir == 135);
	flash150->visible = (flashLightDir == 150);
	flash165->visible = (flashLightDir == 165);
	flash180->visible = (flashLightDir == 180);
	flash195->visible = (flashLightDir == 195);
	flash210->visible = (flashLightDir == 210);
	flash225->visible = (flashLightDir == 225);
	flash240->visible = (flashLightDir == 240);
	flash255->visible = (flashLightDir == 255);
	flash270->visible = (flashLightDir == 270);
	flash285->visible = (flashLightDir == 285);
	flash300->visible = (flashLightDir == 300);
	flash315->visible = (flashLightDir == 315);
	flash330->visible = (flashLightDir == 330);
	flash345->visible = (flashLightDir == 345);
}


void Submarine::CheckNitro()
{

		if ( GetNitro() != 1000 )
		{
			nitroRecharge = true;
		}	

		if ( GetNitro() == 1000 && nitroRecharge == true )
		{
			nitroRecharge = false;
		}

		if ( nitroRecharge == true && GetNitro() != 1000)
		{
			rechargeNitro(1.0);
			//speedBurst = false;
							
		}

}

bool Submarine::useNitro(float ntr)
{

	nitro -= ntr;
	
	if(nitro < 0) nitro = 0;

	return (nitro == 0);

}

float Submarine::rechargeNitro(float ntr)
{
	nitro += ntr;
	
	if(nitro > 1000) nitro = 1000;
	return nitro;
}

float Submarine::GetNitro()
{
	return nitro;
}

void Submarine::DrawNitroBar( SDL_Surface *screen)
{

	int nitro = (int) GetNitro();

	SDL_Rect rcNitroFr = {SCREEN_WIDTH - 220 + (int)(200 - nitro * 0.2) , 10, (int)( nitro * 0.2), 20}; // blue
	//SDL_Rect rcNitroBg = {rcNitroFr.x + rcNitroFr.w, 10, 200 - rcNitroFr.w, 20}; // white

	//SDL_FillRect(screen, &rcNitroBg, SDL_MapRGB(screen->format, 255, 255, 255));
	SDL_FillRect(screen, &rcNitroFr, SDL_MapRGB(screen->format, 0, 0, 255));

}

