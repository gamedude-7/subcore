#include "Particle.h"

/********************************
*            PARTICLE           *
********************************/

Particle::Particle(Sprite *s, SDL_Surface *scr, float px, float py, float vel_x, float vel_y, float gravityX, float gravityY, Uint32 msParticleLife)
{
	sprite = s;
	screen = scr;
	x = px;
	y = py;
	vx = vel_x;
	vy = vel_y;
	g_gravityX = gravityX;
	g_gravityY = gravityY;
	msSpawnTime = SDL_GetTicks();
	msLife = msParticleLife;

	alive = true;
}

void Particle::Update(float speed_scale)
{
	//make sure the particle clipping region is off the edge
	// of the map, but small enough not to overflow
	if(x < -32767
	|| x > 32767
	|| y < -32767
	|| y > 32767)
	{
		alive = false;
	}
	else if( (SDL_GetTicks() - msSpawnTime) >= msLife)
	{
		alive = false;
	}
	else
	{
		vx += g_gravityX/ 10.0f;
		vy += g_gravityY/ 10.0f;

		x += (vx * speed_scale);
		y += (vy * speed_scale);
	}
}

void Particle::Draw(int offset_x, int offset_y)
{
	if(sprite != NULL)
	{
		sprite->setPosition((int)x + offset_x, (int)y + offset_y);
		sprite->Draw(screen);
	}
}

/********************************
*        PARTICLE SYSTEM        *
********************************/

void ParticleSystem::Generate(Sprite *s, SDL_Surface* screen, float cx, float cy, int n, float gravityX, float gravityY, float speed, Uint32 msParticleLife)
{
   // srand ( time(NULL) );

	if (SDL_GetTicks() - timeSinceSpawn > particleWaitTime)
	{
		timeSinceSpawn = SDL_GetTicks();
		
		for (int i = 0; i < n; ++i)
		{
			// calculate the new particle's velocity
			float angle = (float)TWOPI * (float)rand() / (float)RAND_MAX;
			float vel = 2.0f * (float)rand() / (float)RAND_MAX;
			float vx = (float)(vel * speed * cos(angle));
			float vy = (float)(vel * speed * sin(angle));
		
			particles.push_back(new Particle(s, screen, cx, cy, vx, vy, gravityX, gravityY, msParticleLife));
		

			if(particles.size() > max_particles)
			{

				if(particles.front() != NULL) delete particles.front();
				particles.pop_front();

			}
		}
	}
}

void ParticleSystem::Update(float speed_scale) // speed_scale = 1.0f by default
{
	list<Particle*>::iterator it = particles.begin();

	while(it != particles.end())
	{
		// dereference iterator to get particle pointer
		Particle* p = *it;
		
		// update the particle's position if its alive
		if(p->alive)
		{
			p->Update(speed_scale);
			it++;
		}
		else
		{
			// erase particle
			delete p;
			it = particles.erase(it);
		}
	}
}

void ParticleSystem::Draw(int offset_x, int offset_y)
{
	list<Particle*>::iterator it = particles.begin();

	while (it != particles.end())
	{
		// dereference iterator to get particle pointer
		Particle* p = *it;

		if(p->alive)
		{
			p->Draw(offset_x, offset_y);
		}
		it++;
	}
}