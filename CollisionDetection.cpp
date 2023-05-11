#include "CollisionDetection.h"

int Collision::isCollidingBB(Sprite * s1, Sprite * s2)
{
	/** bottom of sprite 1 is above top of sprite 2 */
	if( (s1->getY() + s1->rect.h) < s2->getY() )
		return FALSE;

	/** top of sprite 1 is below bottom of sprite 2 */
	if( s1->getY() > (s2->getY() + s2->rect.h) )
		return FALSE;

	/** right of sprite 1 is less than left of sprite 2 */
	if( (s1->getX()+ s1->rect.w) < s2->getX())
		return FALSE;

	/** left of sprite 1 is greater than right of sprite 2 */
	if( s1->getX() > (s2->getX()+ s2->rect.w) )
		return FALSE;

	return TRUE;
}

int Collision::isColliding(int xpos, int ypos, Sprite * s)
{
	if( (xpos > s->getX()) && (xpos < (s->getX() + s->rect.w)) )
		if( (ypos > s->getY()) && (ypos < (s->getY()+ s->rect.h)) )
			return TRUE;

	return FALSE;
}
