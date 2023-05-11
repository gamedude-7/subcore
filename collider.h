/*******************************************************************************

Coded By: Nicolas Jinchereau
Last Updated: Oct 30th 2010

Collider: This class is for detecting collisions of a circular object along its
velocity vector. The circle can be of any radius. The circle is redirected or
stopped at each collision depending on what is specified in the response member
of the COLLISION_INFO structure. The response member can be set by overloading
the virtual function OnCollision(). TryMove() will attempt to move the object
and take the specified action each time a collision is found.

*******************************************************************************/

#ifndef INC_COLLIDER_H
#define INC_COLLIDER_H

#include "Vector2D.h"
#include "subcoremap.h"

const double SAFE_DIST = 0.001;

#define RESPONSE_SLIDE 0
#define RESPONSE_REBOUND 1
#define RESPONSE_IGNORE 2
#define RESPONSE_STOP 3

#define HF_NO_HIT 0
#define HF_MAP 1
#define HF_FISH 2
#define HF_MINE 3

/* this struct holds info about a collision and is returned by TryMove() */
struct COLLISION_INFO
{
	double t;				/* time along the velocity vector of collision */
	Vector2D base;			/* the base vector of the velocity vector */
	Vector2D position;		/* the position of the object at collision relative to base */
	Vector2D contact_point; /* the contact point of the collision relative to base */

	int reponse;			/* default setting RESPONSE_SLIDE caused object to slide along */
	int hit_flag;			/* walls if collision occurs, this variable tells what was hit */
	int index;				/* index of the object that was hit */
};

class Collider
{
public:
	Collider();
	~Collider();

	/* sets the current edgemap that is to be used for collision */
	bool SetMap(const SubCoreMap *sc_map);

	/* move an object along a given path redirecting it at any collision */
	Vector2D TryMove(Vector2D &position, Vector2D &velocity, double obj_radius, COLLISION_INFO *result);

	/* called by TryMove() for each collision. Set collision_info::response to choose
		how the collision is handled. */
	virtual void OnCollision(COLLISION_INFO *const collision_info){}

private:

	SubCoreMap *map;

	// from TryMove()
	Vector2D Vel;
	Vector2D Remainder;
	double length;
	Vector2D SlideVec;
	double s;
	Vector2D Normal;
	Vector2D Reflection;

	// from LineCollision()
	Vector2D EdgeNormal;	/* normal vector of the line being checked for collision */
	Vector2D Velocity;
	Vector2D Edge;
	double det;
	Vector2D tBasis;
	double u;
	double v;
	Vector2D P; // closest point on the movement vector to the object		
	double obj_rsq;
	double vel_dot_vel;
	Vector2D Vert1;
	Vector2D Vert2;
	double t;
	double dsq;
	double ax1;
	double ay1;
	double ax2;
	double ay2;
	double bx1;
	double by1;
	double bx2;
	double by2;
	double obj_border;
	LINESEGMENT *thisEdge;

	bool TryStoreCollision(COLLISION_INFO *info, Vector2D &P, Vector2D &C, double T, int index, int flag);

	bool LineCollision(Vector2D &start_, 
					   Vector2D &end_, 
					   double obj_radius, 
					   LINESEGMENT &edge_, 
					   Vector2D *rel_position, 
					   Vector2D *rel_contact_point, 
					   double *rel_time);

	
	// pre-allocated variables for LineCollision()

};

#endif /* INC_COLLIDER_H */