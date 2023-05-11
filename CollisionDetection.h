#ifndef COLLISIONDETECTION_H
#define COLLISIONDETECTION_H

#include "SDL.h"
#include "Sprite.h"

class Collision
{
/** Bounding Box collision detection.
	returns true if there is a collision
	returns false if there is no collision
	*/

int isCollidingBB(Sprite*, Sprite*);
	
/** Point inside rectangle collision detection.
	returns true if there is a collision
	returns false if there is no collision
	*/
int isColliding(int, int, Sprite*);
};


#endif
