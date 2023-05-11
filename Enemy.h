#ifndef INC_ENEMY_H
#define INC_ENEMY_H
#include <sstream>
#include "Definitions.h"

#include "Sprite.h"
#include "subWeapons.h"
#include "NPCTracker.h"
#include "FFLLAPI.h"
#include "AStar.h"
#include "sdlfont.h"
//#include "collider.h"

using namespace std;

#define ENEMY_HEALTH	0
#define PLAYER_HEALTH	1
#define RADIUS			2


class Enemy
{
	

protected:

	int health;

	// the spritesheets
	Sprite *image;

	// x and y positions in world space
	
	Vector2D velocity;

	/*Collider collider;
	COLLISION_INFO info;*/
public:
Vector2D position;
	Enemy();
	virtual ~Enemy();

	int LoadSprite(const char *filename, int x, int y, int width = -1, int height = -1, int rows = 1, int columns = 1, int alpha = -1);
	const Sprite *GetSpritePtr() {return image;}

	virtual void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	virtual void Update(float speedFactor = 1.0f, int num_frames = 0);

	void SetSpriteRow(Uint16 row);
	void SetSpriteColumn(Uint16 col);
	Uint16 GetSpriteRow();
	Uint16 GetSpriteColumn();

	void SetVisible(bool visible);
	bool isVisible();

	void SetHealth(int health);
	int GetHealth();
	
	void SetPosition(Vector2D &pos);
	void SetPosition(double x, double y);
	Vector2D GetPosition();

	void SetVelocity(Vector2D &vel);
	void SetVelocity(double x, double y);
	Vector2D GetVelocity();	

};

/*******************************************  Turret  ***********************************************************/

class Turret : public Enemy
{
public:
	
	Turret();
	~Turret();
	Turret(double x, double y);
	Turret(Vector2D &position);

	int DoDamage(int damage); // returns new health (0 if dead)
	void Kill(); // this turret gets destoryed, not turret go kill sub

	int Detect(Vector2D &sub_pos);
	void Update(double speedFactor = 1.0f, int num_frames = 0);

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Fire(Vector2D position, Vector2D velocity, int frame, int row, float bullet_speed);
	void Aim( double angleInDegrees );
	PlasmaBall *plasmaBall;
	
private:
	double angle;
	Vector2D sub_position;
	Vector2D attack_vector; // turret's plasma ball attack vector
	Vector2D turret_aim_direction; // direction of the turret's aim
};

//*******************************************  Roaming Drone  ***********************************************************/

class RoamingDrone : public Enemy
{
public:

	~RoamingDrone();
	RoamingDrone();	
	RoamingDrone(double x, double y, UndirectedGraph graph, vector<SEGMENTLOOP> mapEdgeBorders);
	RoamingDrone(Vector2D &position);

	void Spawn(double x, double y);
	int DoDamage(int damage); // returns new health (0 if dead)
	void Kill();

	void UpdateState(Vector2D submarinePosition, double speed_scale);
	void ChangeState(StateType state) { CurrentState = state; } 
	void Attack(Vector2D submarinePosition, double speed_scale);
	void Patrol();
	void Deceased();
	
	double getRange() { return range; }
	double getRangeZone() { return range_zone; }
	AStar astar;
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
private:
	double range; //distance between sub and drone
	double health; // Drone health
	double range_zone;
	StateType CurrentState;
	int current_state;
	int state_child;	
	Vector2D attackVector;
	double distance;
	vector<Vector2D> path;
	unsigned int nextPathIndex;
	vector<SEGMENTLOOP> borders;	
	bool foundCollision;
	SDL_Color *color; 
	SDLFont *text;
};


//*******************************************  Mini Boss  ***********************************************************/

class MiniBoss : public Enemy
{
public:
	~MiniBoss();
	MiniBoss();

};


//*******************************************  FinalBoss  ***********************************************************/

class FinalBoss : public Enemy
{
public:

	~FinalBoss();
	FinalBoss();
};

//*******************************************  AnglerFish  ***********************************************************/

//class AnglerFish : public Enemy
//{
//public:
//	~AnglerFish();
//	AnglerFish(double x, double y);
//	void Kill();
//};

class AnglerFish : public Enemy
{
public:

	~AnglerFish();
	AnglerFish();	
	AnglerFish(double x, double y, UndirectedGraph graph, vector<SEGMENTLOOP> mapEdgeBorders);
	AnglerFish(Vector2D &position);

	void Spawn(double x, double y);
	int DoDamage(int damage); // returns new health (0 if dead)
	void Kill();

	void UpdateState(Vector2D submarinePosition, double speed_scale);
	void ChangeState(StateType state) { CurrentState = state; } 
	void Attack(Vector2D submarinePosition, double speed_scale);
	void Patrol();
	void Deceased();
	
	double getRange() { return range; }
	double getRangeZone() { return range_zone; }
	AStar astar;

private:
	double range; //distance between sub and drone
	double health; // Drone health
	double range_zone;
	StateType CurrentState;
	int current_state;
	int state_child;	
	Vector2D attackVector;
	double distance;
	vector<Vector2D> path;
	unsigned int nextPathIndex;
	vector<SEGMENTLOOP> borders;
	bool foundCollision;
};


//*******************************************  ElectricEel  ***********************************************************/

//class ElectricEel : public Enemy
//{
//public:
//
//	~ElectricEel();
//	ElectricEel(double x, double y);
//	void Kill();
//};


class ElectricEel : public Enemy
{
public:

	~ElectricEel();
	ElectricEel();	
	ElectricEel(double x, double y, UndirectedGraph graph, vector<SEGMENTLOOP> mapEdgeBorders);	

	void Spawn(double x, double y);
	int DoDamage(int damage); // returns new health (0 if dead)
	void Kill();

	void UpdateState(Vector2D submarinePosition, double speed_scale, int frame_incr);
	void ChangeState(StateType state) { CurrentState = state; } 
	void Attack(Vector2D submarinePosition, double speed_scale);
	void Patrol();
	void Deceased();
	
	double getRange() { return range; }
	double getRangeZone() { return range_zone; }
	AStar astar;
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	StateType getCurrentState() { return CurrentState; }
private:
	double range; //distance between sub and eel
	//double health; // eel health
	double range_zone;
	StateType CurrentState;
	int current_state;
	int state_child;	
	Vector2D attackVector;
	double distance;
	vector<Vector2D> path;
	unsigned int nextPathIndex;
	vector<SEGMENTLOOP> borders;	
	bool foundCollision;
	double attack_speed;
	/*SDL_Color *color; 
	SDLFont *text;*/	
};

//*******************************************  PirateShip  ***********************************************************/

class PirateShip : public Enemy
{

public:

	~PirateShip();
	PirateShip(double x, double y);
	void Kill();
	int DoDamage(int damage);
	void Update( Turret *turret, float speedFactor = 1.0f, int num_frames = 0);
	int Detect(Vector2D &sub_pos);
private:
	Vector2D sub_position;
	Vector2D attack_vector;
};


//*******************************************  StingRay  ***********************************************************/

//class StingRay : public Enemy
//{
//public:
//
//	~StingRay();
//	StingRay(double x, double y);
//	void Kill();
//};


class StingRay : public Enemy
{
public:

	~StingRay();
	StingRay();	
	StingRay(double x, double y, UndirectedGraph graph, vector<SEGMENTLOOP> mapEdgeBorders);
	StingRay(Vector2D &position);

	void Spawn(double x, double y);
	int DoDamage(int damage); // returns new health (0 if dead)
	void Kill();

	void UpdateState(Vector2D submarinePosition, double speed_scale, int frame_incr);
	void ChangeState(StateType state) { CurrentState = state; } 
	void Attack(Vector2D submarinePosition, double speed_scale, int frame_incr);
	void Patrol(double speed_scale);
	void Deceased();
	void Chase();
	double getRange() { return range; }
	double getRangeZone() { return range_zone; }
	AStar astar;

private:
	double range; //distance between sub and drone
	double health; // stingray health
	double range_zone;
	StateType CurrentState;
	int current_state;
	int state_child;	
	Vector2D attackVector;
	Vector2D patrolVector;
	Vector2D attackingVector;
	Vector2D directionVector;
	Vector2D randomVector;
	Vector2D randomVertexVector;
	double distance;
	double randomDistance;
	vector<Vector2D> path;
	unsigned int nextPathIndex;
	vector<SEGMENTLOOP> borders;
	double attackDistanceTraveled;
	bool foundCollision;
};

//*******************************************  JellyFish  ***********************************************************/

class JellyFish : public Enemy
{
public:

	~JellyFish();
	JellyFish();
};

/*******************************************  FISHSCHOOL  ***********************************************************/
class Fish : public Enemy
{
public:
	Fish();
	Fish(SEGMENTLOOP &fish_path, double enemySpeed);
	~Fish();
	void Update(double speed_scale, int frame_increment);
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Freeze();
private:
	NPCTracker *tracker;
	bool freeze;
};

enum MINESTATES
{
	MINE_STABLE,
	MINE_SHOT,
	MINE_START_EXPLOSION,
	MINE_EXPLODING,
	MINE_DEAD
};

class Mine : public Enemy
{
public:
	Mine(double x, double y);
	int Update(Vector2D subScreenPos, int frame_increment, bool mineGotShot);
	~Mine();
	void Kill();
private:
	int state;
};
#endif /* INC_ENEMY_H */