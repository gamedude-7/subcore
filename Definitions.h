#ifndef DEFINITIONS_H
#define DEFINITIONS_H



#include <SDL.h>
#include <sdl_ttf.h>
#include <sdl_image.h>
#include <sdl_mixer.h>

//#include "collider.h"

#include <iostream>
#include <vector>
#include <list>
#include <math.h>
#include <time.h>
#include <assert.h>
#include <Windows.h>


#include "Vector2D.h"

#define TRUE 1
#define FALSE 0

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define LASER_SPEED 20
#define LASER_COOL 200 // milliseconds

#define PLASMA_BALL_SPEED 5

#define TURRET_RANGE 600
#define TURRET_DAMAGE 5

#define FISHSPEED 5.0

#define ATTACK_SPEED 5
#define EPSILON 0.0001

#define CURRENT_SPEED (4.0f)
#define CURRENT_SEC_TO_TOP_SPEED (1.0f)
//#define CURRENT_SPEED (4.0f)
///#define CURRENT_SEC_TO_TOP_SPEED (1.0f)

class LINESEGMENT
{
public:
	Vector2D v1;
	Vector2D v2;

	// U = p0 + t * S1 
	// V = p2 + t * S2
	bool intersect(LINESEGMENT line2)
	{
		//Vector2D s1, s2;
		//double s, t;
		//Vector2D p2 = Vector2D(line2.v1.x,line2.v1.y);			
		//s1.x = v2.x - v1.x;
		//s1.y = v2.y - v1.y;
		//s2.x = line2.v2.x-line2.v1.x;
		//s2.y = line2.v2.y-line2.v1.y;

		//// |s2x - s1x| |s| = |(p0x - p2x)|
		//// |s2y - s1y| |t| = |(p0y - p2y)|
		////      A       x  = B
		//// s = det(A1)/Det - Determinent of 1st column of A replaced with B/Determinent of A
		//s = (-s1.y*(v1.x-p2.x) + s1.x*(v1.y-p2.y))/(-s2.x*s1.y + s1.x*s2.y);
		//// s = det(A1)/Det - Determinent of 2nd column of A replaced with B/Determinent of A
		//t = ( s2.x*(v1.y-p2.y) - s2.y*(v1.x-p2.x))/(-s2.x*s1.y + s1.x*s2.y);
		//if (s>0 && s<1 && t>0 && t<1)
		//	return true;
		//else 
		//	return false;

		Vector2D u = v2 - v1;
		Vector2D v = line2.v2 - line2.v1;

		float D = (float)(u.x * v.y - u.y * v.x);

		//parallel test
		if (fabs(D) < EPSILON)
			return false;

		Vector2D w = v1 - line2.v1;

		float s = (float)(v.x * w.y - v.y * w.x);

		if (s < 0 || s > D)
			return false;

		float t = (float)(u.x * w.y - u.y * w.x);

		if (t < 0 || t > D)
			return false;

		/*cVector2 intersectPt = a + u * (s/d);*/

		//or b + v * (t/d);
		return true;
	}
};

typedef std::vector<LINESEGMENT> SEGMENTLOOP;

enum GAMEMODE
{
	GAME_ERROR = -1, // no action should be taken if a menu or game returns this
	EXIT_GAME,
	EXTRA_SHOW,
	MAIN_MENU,
	//MOVIE_1,
	//MOVIE_2,
	//MOVIE_3,
	//MOVIE_4,
	//MOVIE_5,
	//MOVIE_6,
	MOVIE_7,
	LEVEL_1,
	LEVEL_2,
	LEVEL_3,
	LEVEL_4,
	LEVEL_5,
	LEVEL_6
};

enum StateType{ CHASE = 0, ATTACK, PATROL, DECEASED };
//const double PI = 3.141592535f;
//const double HALFPI = PI / 2.0f;
//const double TWOPI = PI * 2.0f;
//const double RAD = PI / 180.0f;

#define round(x) ((x >= 0) ? ((long)((double)x + 0.5)) : ((long)((double)x - 0.5)))

#define PI 3.1415926535897932384626433832795
#define TWOPI (PI * 2)
#define RADIANS(x) ((double)x * (PI / 180.0))
#define DEGREES(x) ((double)x * (180.0 / PI))
#endif