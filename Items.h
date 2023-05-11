#ifndef HEALTHPACK_H
#define HEALTHPACK_H

#include "Definitions.h"
#include "Sprite.h"
#include "Vector2D.h"

class HealthPack : public Sprite
{
public:
	HealthPack();
	~HealthPack();
	
	HealthPack(double x, double y);

	double getX() const { return position.x; }
	double getY() const { return position.y; }

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Update(int frame_increment);
private:
	
	Vector2D position;
};

class Civilian : public Sprite
{
public:
	Civilian();
	~Civilian();
	
	Civilian(double x, double y);

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Update(int frame_increment);
private:

	Vector2D position;
};

class LaserDrill : public Sprite
{
public:
	LaserDrill();
	~LaserDrill();
	
	LaserDrill(double x, double y);

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	Vector2D getWorldPosition() { return position; }
private:

	Vector2D position;
};

class CampaignSign : public Sprite
{
public:
	CampaignSign();
	~CampaignSign();
	
	CampaignSign(double x, double y);

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	Vector2D getWorldPosition() { return position; }
private:

	Vector2D position;
};

class Generator : public Sprite
{
public:
	Generator();
	~Generator();
	
	Generator(double x, double y);

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	Vector2D getWorldPosition() { return position; }
private:

	Vector2D position;
};

class Ore : public Sprite
{
public:
	Ore();
	~Ore();
	
	Ore(double x, double y);

	double getX() const { return position.x; }
	double getY() const { return position.y; }

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
private:

	Vector2D position;
};

class Crystal : public Sprite
{
public:
	Crystal();
	~Crystal();
	
	Crystal(double x, double y);

	double getX() const { return position.x; }
	double getY() const { return position.y; }

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
private:

	Vector2D position;
};

class ElectricSurges : public Sprite
{
public:
	ElectricSurges();
	~ElectricSurges();
	
	ElectricSurges(double x, double y);

	double getX() const { return position.x; }
	double getY() const { return position.y; }

	void Draw(SDL_Surface *screen, int offset_x, int offset_y);
	void Update(int frame_increment, bool &playSound);
private:
	clock_t surgeEndTime;
	clock_t surgeStartTime;
	Vector2D position;
	int random;
};


#endif