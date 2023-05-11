#ifndef INC_SUBMARINE_H
#define INC_SUBMARINE_H

#include "Definitions.h"
#include "Sprite.h"
#include "Vector2D.h"
#include <cmath>

class Submarine : public Sprite
{
private:
	int health;
	float nitro;
public:
	
	Submarine();
	Submarine(char* spritesheet);
	~Submarine();

	// all the flashlight sprites
	Sprite *flash000;
	Sprite *flash015;
	Sprite *flash030;
	Sprite *flash045;
	Sprite *flash060;
	Sprite *flash075;
	Sprite *flash090;
	Sprite *flash105;
	Sprite *flash120;
	Sprite *flash135;
	Sprite *flash150;
	Sprite *flash165;
	Sprite *flash180;
	Sprite *flash195;
	Sprite *flash210;
	Sprite *flash225;
	Sprite *flash240;
	Sprite *flash255;
	Sprite *flash270;
	Sprite *flash285;
	Sprite *flash300;
	Sprite *flash315;
	Sprite *flash330;
	Sprite *flash345;

	int angle;
	int getX() { return Sprite::getX(); }
	int getY() { return Sprite::getY(); }
	Vector2D direction;
	SDL_Rect getRect() { return Sprite::rect; }


	/** Initializing a submarine sprite requires that you pass in:
	
	submarine - a pointer to the submarine variable created
	return value: 0 success, -1 failure
	*/

	int Init(char* spritesheet);

	/** This function draws the sprite onto a destination surface */
	void Draw( SDL_Surface *dest_surf);
	void DrawGhost( SDL_Surface *dest_surf, Vector2D velocity);

	void AnimateToDirection(Vector2D D, Uint16 num_frames);
	Vector2D GetSpriteDirection();

	int GetHealth();
	bool DoDamage(int hp); // returns false if dead
	int Heal(int hp); // returns current health
	bool IsDead();

	void DrawNitroBar( SDL_Surface *screen);
	void CheckNitro();
	bool speedBurst;
	bool useNitro(float ntr);
	float rechargeNitro(float ntr);
	bool nitroRecharge;
	float GetNitro();
} ;




#endif /* INC_SUBMARINE_H */
