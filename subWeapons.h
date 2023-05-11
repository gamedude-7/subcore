#ifndef SUBWEAPONS_H
#define SUBWEAPONS_H

#include "Definitions.h"
#include "Sprite.h"
#include "Vector2D.h"
#include <list>

class Ordnance
{
public:
	Vector2D getVelocity() { return velocity; }
	virtual void Fire(int startX, int startY, int targetX, int targetY){}
protected:

	int maxAmmo;
	int ammoCount;
	int ammoDamage;
	float fXPos, fYPos;
	Vector2D velocity;
};


class Projectile
{
public:
	Projectile(Vector2D &position, Vector2D &velocity, Sprite *sprite, int spriteFrame, int spriteRow = 0);
	~Projectile(){}
	
	virtual void Update(std::vector<SEGMENTLOOP> &borders, double speed_scale = 1.0f);
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);

	bool CheckCollision(Sprite *sprite, int offset_x, int offset_y, Vector2D *contactPoint = NULL);
	
	bool alive;

protected:

	Vector2D pos;
	Vector2D vel;
	Sprite *s;
	int frame;
	int row;
};


class Weapon
{
public:
	Weapon() {}
	Weapon(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool = 0);
	~Weapon();

	// Fire the laser!
	virtual void Fire(Vector2D position, Vector2D velocity, int frame, float bullet_speed);

	// update the position of the laser beam
	virtual void UpdateBullets( std::vector<SEGMENTLOOP> &borders, double speed_factor = 1.0f);

	// draw the laser beam on the screen with the
	// given offset from its worldspace position
	virtual void Draw(SDL_Surface *screen, int offset_x, int offset_y);

	// check if any of the laser beams are hitting the sprite
	bool CheckLaserCollision(Sprite *sprite, int offset_x, int offset_y, Vector2D *contactPoint = NULL);

	// Reload the laser. -1 means full reload
	void Reload(int nBullets = -1);

	// gets the number of laser beams left to fire
	int GetAmmoRemaining();

	// get the maximum ammo this weapon can hold
	int GetMaxAmmo();

	// get the time in milliseconds since the laser was last fired
	Uint32 TimeSinceFired();
	Uint32 GetWeaponCoolTime();

	// empty bullets
	void ClearBullets();

	
protected:
	Sprite *bullet;
	// the image representing the laser beam
	

	std::list<Projectile*> bullets;
	int maxAmmo;
	int ammo;
	int dmg;
	Uint32 lastFire;
	Uint32 weaponCoolTime;
//private:

	
};

class Plasma: public Projectile
{
public:
	Plasma(Vector2D &position, Vector2D &velocity, Sprite *sprite, int spriteRow);
	~Plasma(){}
	void Update(Vector2D turretPosition, double speed_scale = 1.0f );
};

class PlasmaBall : public Weapon
{
public:
	PlasmaBall(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool = 0);
	~PlasmaBall() { Weapon::ClearBullets(); }

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Fire(Vector2D position, Vector2D velocity, int row, float bullet_speed);
	void UpdateBullets(double speed_factor, Vector2D turretPosition);
};

class SonicPulse
{
public:
	SonicPulse(Vector2D &position, Vector2D &velocity, Sprite *sprite, int spriteRow);
	~SonicPulse(){}
	
	void Update(Vector2D subPos, double speed_scale = 1.0f);
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);

	bool CheckCollision(Sprite *sprite, int offset_x, int offset_y);

	bool alive;

private:

	Vector2D pos;
	Vector2D vel;
	Sprite *s;
	int frame;
	int row;
};

class Pulse
{

public:

	Pulse(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool = 0);
	~Pulse();

	// Fire the laser!
	void Fire(Vector2D position, Vector2D velocity, int row, float bullet_speed);

	// update the position of the pulse
	void UpdatePulse(Vector2D subPosition, double speed_factor = 1.0f);

	// draw the laser beam on the screen with the
	// given offset from its worldspace position
	void Draw(SDL_Surface *screen, int offset_x, int offset_y);

	// check if any of the laser beams are hitting the sprite
	bool CheckPulseCollision(Sprite *sprite, int offset_x, int offset_y);

	// Reload the laser. -1 means full reload
	void Reload(int nPulse = -1);

	// gets the number of laser beams left to fire
	int GetAmmoRemaining();

	// get the maximum ammo this weapon can hold
	int GetMaxAmmo();

	// get the time in milliseconds since the laser was last fired
	Uint32 TimeSinceFired();

	void ClearPulses();

private:
	
	std::list<SonicPulse*> pulses;

	// the image representing the laser beam
	Sprite *PulseImage;

	

	int maxAmmo;
	int ammo;
	int dmg;
	Uint32 lastFire;
	Uint32 weaponCoolTime;

};
//
//class PlasmaBall : public Ordnance
//{
//private:
//	
//public :
//	Sprite *laserImage;
//	int worldX, worldY;
//	void fire(int srcX, int srcY, int targetX, int targetY);
//	PlasmaBall () {}
//	PlasmaBall (float x, float y,int maxAmmo, int ammoCount, int ammoDamage, int velocityX, int velocityY)
//	{
//		Ordnance::fXPos = x;
//		Ordnance::fYPos = y;
//		Ordnance::ammoCount = ammoCount;
//		Ordnance::maxAmmo = maxAmmo;
//		Ordnance::ammoDamage = ammoDamage;
//		Ordnance::velocity = Vector2D(velocityX,velocityY);
//		/*Ordnance::velocityX = velocityX;
//		Ordnance::velocityY = velocityY;*/
//		laserImage = new Sprite("Images/SC_SPRITE_Laser-01.png",0,0,40,40,16,1,100);		
//		worldX=0;
//		worldY=0;
//	}
//
//	void setWorldPosition(int x , int y)
//	{
//		worldX = x;
//		worldY = y;
//	}
//	
//	int getWorldX() { return worldX; }
//	int getWorldY() { return worldX; }
//	void setVelocityX(int vx)
//	{
//		Ordnance::velocity.x = vx;
//	}
//
//	void setVelocityY(int vy)
//	{
//		Ordnance::velocity.y = vy;
//	}
//
//	double getVelocityX()
//	{
//		return Ordnance::velocity.x;
//	}
//
//	double getVelocityY()
//	{
//		return Ordnance::velocity.y;
//	}
//	
//};
#endif