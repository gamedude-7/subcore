/*******************************************************************************

Coded By: Nicolas Jinchereau
Last Updated: Oct 24th 2010

SubMotion: This class designed specifically for the game SubCore by Pixel Hype
Studios. It implements velocity for and acceleration for the sub, and stores the
position and other information internally. A framecounter must be initialized and
provided to this class during initialization for it to work. The speed and the
acceleration of the sub must also be set either in the constructor or by
explicitly calling Initialize(). AddForce() will add a vector with the length
specified as acceleration to the velocity vector each time it is called. The
velocity will decay by that same amount each time AddForce() is called with a
(0, 0) direction vector. The sub's position is set when SetMap() is called to
select an edgemap.

*******************************************************************************/

#ifndef INC_SUBMOTION_H
#define INC_SUBMOTION_H

#include "Definitions.h"
#include "Vector2D.h"
#include "collider.h"
#include "framecounter.h"

/* derive a class from Collider so OnCollision can be overloaded */
class MCollider : public Collider
{
public:
	/* called by TryMove() when a collision happens */
	void OnCollision(COLLISION_INFO *const collision_info);
};

class SubMotion
{
public:

	COLLISION_INFO &getCollisionInfo()
	{
		return info;
	}
	SubMotion();
	SubMotion(FrameCounter *framecounter);
	~SubMotion();

	bool Initialize(FrameCounter *framecounter);
	
	bool Move(Vector2D direction, bool speed_burst);

	Vector2D GetSubPosition();
	void SetSubPosition(double x, double y);
	
	int GetSubXPosition();
	int GetSubYPosition();
	bool SetMap(SubCoreMap *map);

	SubCoreMap *map;

	Vector2D sub_velocity;

	Vector2D getVelocity() 
	{
		return sub_velocity; 
	}
private:

	MCollider collider;
	COLLISION_INFO info;	/* holds information about collsions */
	FrameCounter *fcounter;
	Vector2D position;

	bool initialized;

	void ZeroValues();
};

#endif /* INC_SUBMOTION_H */