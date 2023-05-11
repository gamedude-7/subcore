#ifndef INC_PARTICLE_H
#define INC_PARTICLE_H

#include "Definitions.h"
#include "Sprite.h"
#include <cstdlib>
#include <cmath>
#include <list>

using namespace std;

class Particle
{

public:
	Particle(Sprite *s, SDL_Surface *scr, float px, float py, float vel_x, float vel_y, float gravityX, float gravityY, Uint32 msParticleLife = 3000);
	~Particle(){}

	float x, y;
	float vx, vy;
	Uint32 color;
	bool alive;
	Sprite *sprite;
	SDL_Surface *screen;
	float g_gravityX;
	float g_gravityY;

	Uint32 msSpawnTime;
	Uint32 msLife;

	void Update(float speed_scale = 1.0f);
	void Draw(int offset_x, int offset_y);

private:
	

};

class ParticleSystem
{
public:

	ParticleSystem(Uint32 max_particles = 1000, Uint32 particleWaitTime = 0)
	{
		this->max_particles = max_particles;
		this->particleWaitTime = particleWaitTime;
		this->timeSinceSpawn = 0;
	}
	
	~ParticleSystem(){
	};

	void Generate(Sprite *s, SDL_Surface *screen, float cx, float cy, int n, float gravityX, float gravitY, float speed = 1.0f, Uint32 msParticleLife = 3000);

	void Update(float speed_scale = 1.0f);
	void Draw(int offset_x = 0, int offset_y = 0);

private:

	list<Particle*> particles;

	Uint32 max_particles;
	Uint32 particleWaitTime;
	Uint32 timeSinceSpawn;
};

#endif /* INC_PARTICLE_H */