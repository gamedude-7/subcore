#include "subWeapons.h"

/***************************
*       PROJECTILE         *
***************************/

Projectile::Projectile(Vector2D &position, Vector2D &velocity, Sprite *sprite, int spriteFrame, int spriteRow)
{
	pos = position;
	vel = velocity;
	s = sprite;
	frame = spriteFrame;
	row = spriteRow;
	alive = true;
}

void Projectile::Update(std::vector<SEGMENTLOOP> &borders, double speed_scale)
{	
	LINESEGMENT line;
	line.v1 = this->pos;
	if(pos.x < -32767
	|| pos.x > 32767
	|| pos.y < -32767
	|| pos.y > 32767)	
	{
		// kill the bullet if it reaches the end of the world
		
		alive = false;
	}
	else
	{
		//update the particles world position
		pos += (vel * speed_scale);
	}
	
	if ( alive )
	{
		line.v2 = pos;
		for(Uint16 i = 0; i < borders.size(); i++)
		{
			for(Uint16 seg = 0; seg < borders[i].size(); seg++)
			{
				if (line.intersect(borders[i][seg]))
				{
					alive = false;
					break;
				}
			}
		}
	}
}

void Projectile::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	if(frame != -1)
	{
		s->setPosition((int)pos.x + offset_x ,(int)pos.y + offset_y );
		s->setCurrentFrame(frame);
		s->setRow(row);
		s->Draw(screen);
	}
}

bool Projectile::CheckCollision(Sprite *sprite, int offset_x, int offset_y, Vector2D *contactPoint)
{
	s->setPosition((int)pos.x + offset_x, (int)pos.y + offset_y);
	bool foundCollision = s->CheckCollision(sprite);

	if(foundCollision == true)
	{
		alive = false;
		if (contactPoint != NULL)
		{
			*contactPoint = pos;
		}
	}
	return foundCollision;
}

/***************************
*         WEAPON           *
***************************/

Weapon::Weapon(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool)
{
	bullet = new Sprite(sprite_name, 0, 0, 40, 40, 24, 1);
	bullet->visible = true;

	maxAmmo = ammoPerLoad;
	ammo = maxAmmo;
	dmg = damage;
	weaponCoolTime = weaponCool;
	lastFire = 0;
}

Weapon::~Weapon()
{
	ClearBullets();
	if(bullet != NULL) delete bullet;
}

Uint32 Weapon::GetWeaponCoolTime()
{
	return weaponCoolTime;
}

void Weapon::Fire(Vector2D position, Vector2D velocity, int frame, float bullet_speed)
{
	// don't fire if the laser is out of ammo
	if( TimeSinceFired() > weaponCoolTime)
	{
		// give the velocity a length of 1
		velocity.Normalize();

		// set the length of the velocity vector to laser beam's speed
		velocity *= bullet_speed;
		
		// make sure the laser image is centered on the sub
		position.x -= (bullet->getTileWidth() / 2);
		position.y -= (bullet->getTileHeight() / 2);
		bullet->setPosition((int)position.x, (int)position.y);
		// add the new laser beam to the list
		bullets.push_back(new Projectile(position, velocity, bullet, frame));

		// do not allow more than 100 laser beams on screen at a time
		if(bullets.size() > 100)
		{
			// delete the oldest laser beam
			if(bullets.front() != NULL) delete bullets.front();
			bullets.pop_front();
		}

		// subtrack one from ammo
		ammo--;

		// store the time that the laser was fired
		lastFire = SDL_GetTicks();
	}
}

void Weapon::Reload(int nBullets)
{
	if(nBullets = -1)
		ammo = maxAmmo;
	else
		ammo += nBullets;
}

Uint32 Weapon::TimeSinceFired()
{
	return SDL_GetTicks() - lastFire;
}

int Weapon::GetAmmoRemaining()
{
	return ammo;
}

int Weapon::GetMaxAmmo()
{
	return maxAmmo;
}

void Weapon::UpdateBullets(std::vector<SEGMENTLOOP> &border, double speed_factor)
{
	std::list<Projectile*>::iterator it = bullets.begin();
	Projectile *b;

	while(it != bullets.end())
	{
		b = *it;

		if(b->alive)
		{
			// udpate particle's postion
			b->Update(border, speed_factor);
			it++;
		}
		else
		{
			// erase particle
			delete b;
			it = bullets.erase(it);
		}
	}
}

void Weapon::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	std::list<Projectile*>::iterator it = bullets.begin();
	Projectile *b;

	while(it != bullets.end())
	{
		b = *it;
		if(b->alive == true)
		{
			// if this particle is alive, draw it
			b->Draw(screen, offset_x, offset_y);
		}
		it++;
	}
}

bool Weapon::CheckLaserCollision(Sprite *sprite, int offset_x, int offset_y, Vector2D *contactPoint)
{
	std::list<Projectile*>::iterator it = bullets.begin();	
	Projectile *b;

	bool foundCollision = false;

	while(it != bullets.end() && foundCollision == false)
	{
		b = *it;
		if(b->alive == true)
		{
			foundCollision = b->CheckCollision(sprite, offset_x, offset_y, contactPoint);
		}
		it++;
	}

	return foundCollision;
}

void Weapon::ClearBullets()
{
	while(!bullets.empty())
	{
		if(bullets.front() != NULL) delete bullets.front();
		bullets.pop_front();
	}
}



SonicPulse::SonicPulse(Vector2D &position, Vector2D &velocity, Sprite *sprite, int spriteRow)
{
	pos = position;
	vel = velocity;
	s = sprite;	
	row = spriteRow;
	alive = true;
}

void SonicPulse::Update(Vector2D subPos, double speed_scale )
{	
	if(pos.x < -32767
	|| pos.x > 32767
	|| pos.y < -32767
	|| pos.y > 32767)
	{
		// kill the bullet if it reaches the end of the world
		alive = false;
	}
	else
	{
		//update the particles world position
		pos += (vel * speed_scale);
		Vector2D vec = subPos - pos;
		double length = vec.Length();
		if ( length < 100 )
		{
			frame = 0;
		}
		else if ( length < 200)
		{
			frame = 1;
		}
		else
		{
			frame = 2;
		}
	}
}

void SonicPulse::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	if(frame != -1)
	{
		s->setPosition((int)pos.x + offset_x, (int)pos.y + offset_y);
		s->setRow(row);
		s->setCurrentFrame(frame);
		s->Draw(screen);
	}
}

bool SonicPulse::CheckCollision(Sprite *sprite, int offset_x, int offset_y)
{
	s->setPosition((int)pos.x + offset_x, (int)pos.y + offset_y);
	bool foundCollision = s->CheckCollision(sprite);

	if(foundCollision == true)
		alive = false;
	return foundCollision;
}

Pulse::Pulse(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool)
{
	PulseImage = new Sprite(sprite_name, 0, 0, 85, 85, 12, 3);
	PulseImage->visible = true;

	maxAmmo = ammoPerLoad;
	ammo = maxAmmo;
	dmg = damage;
	weaponCoolTime = weaponCool;
	lastFire = 0;

}

Pulse::~Pulse()
{
	ClearPulses();
	if(PulseImage != NULL) delete PulseImage;
}

void Pulse::Fire(Vector2D position, Vector2D velocity, int row, float bullet_speed)
{
	// don't fire if the laser is out of ammo
	if( TimeSinceFired() > weaponCoolTime)
	{
		// give the velocity a length of 1
		velocity.Normalize();

		// set the length of the velocity vector to laser beam's speed
		velocity *= bullet_speed;
		
		// make sure the laser image is centered on the sub
		position.x -= (PulseImage->getTileWidth() / 2);
		position.y -= (PulseImage->getTileHeight() / 2);

		// add the new pulse to the list
		pulses.push_back(new SonicPulse(position, velocity, PulseImage, row ));

		// do not allow more than 100 laser beams on screen at a time
		if(pulses.size() > 100)
		{
			// delete the oldest laser beam
			if(pulses.front() != NULL) delete pulses.front();
			pulses.pop_front();
		}

		// subtrack one from ammo
		ammo--;

		// store the time that the laser was fired
		lastFire = SDL_GetTicks();
	}
}



void Pulse::Reload(int nPulse)
{
	if(nPulse = -1)
		ammo = maxAmmo;
	else
		ammo += nPulse;
}

Uint32 Pulse::TimeSinceFired()
{
	return SDL_GetTicks() - lastFire;
}

int Pulse::GetAmmoRemaining()
{
	return ammo;
}

int Pulse::GetMaxAmmo()
{
	return maxAmmo;
}


void Pulse::UpdatePulse(Vector2D subPosition, double speed_factor)
{
	std::list<SonicPulse*>::iterator it = pulses.begin();
	SonicPulse *p;

	while(it != pulses.end())
	{
		p = *it;

		if(p->alive)
		{
			// udpate particle's postion
			p->Update(subPosition, speed_factor);
			it++;
		}
		else
		{
			// erase particle
			delete p;
			it = pulses.erase(it);
		}
	}
}

void Pulse::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	std::list<SonicPulse*>::iterator it = pulses.begin();
	SonicPulse *p;

	while(it != pulses.end())
	{
		p = *it;
		if(p->alive == true)
		{
			// if this particle is alive, draw it
			p->Draw(screen, offset_x, offset_y);
		}
		it++;
	}
}

bool Pulse::CheckPulseCollision(Sprite *sprite, int offset_x, int offset_y)
{
	std::list<SonicPulse*>::iterator it = pulses.begin();
	SonicPulse *p;

	bool foundCollision = false;

	while(it != pulses.end() && foundCollision == false)
	{
		p = *it;
		if(p->alive == true)
		{
			foundCollision = p->CheckCollision(sprite, offset_x, offset_y);
		}
		it++;
	}

	return foundCollision;
}

void Pulse::ClearPulses()
{
	while(!pulses.empty())
	{
		if(pulses.front() != NULL) delete pulses.front();
		pulses.pop_front();
	}
}

PlasmaBall::PlasmaBall(int ammoPerLoad, int damage, const char *sprite_name, Uint32 weaponCool)
{
	bullet = new Sprite(sprite_name, 0, 0, 74, 74, 24, 3);
	bullet->visible = true;

	maxAmmo = ammoPerLoad;
	ammo = maxAmmo;
	dmg = damage;
	weaponCoolTime = weaponCool;
	lastFire = 0;
}

void PlasmaBall::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	std::list<Projectile*>::iterator it = bullets.begin();
	Projectile *b;

	while(it != bullets.end())
	{
		b = *it;
		if(b->alive == true)
		{
			// if this particle is alive, draw it
			bullet->setPosition(offset_x, offset_y);
			b->Draw(screen, offset_x - (int)((bullet->getTileWidth()/2)-37) , offset_y - (int)((bullet->getTileHeight()/2)-37) );
		}
		it++;
	}
}

void PlasmaBall::Fire(Vector2D position, Vector2D velocity, int row, float bullet_speed)
{
	// don't fire if the laser is out of ammo
	if( TimeSinceFired() > weaponCoolTime)
	{
		// give the velocity a length of 1
		velocity.Normalize();

		// set the length of the velocity vector to laser beam's speed
		velocity *= bullet_speed;
		
		// make sure the laser image is centered on the sub
		position.x -= (bullet->getTileWidth() / 2);
		position.y -= (bullet->getTileHeight() / 2);		
		
		// add the new laser beam to the list
		bullets.push_back(new Projectile(position, velocity, bullet, 0, row));

		// do not allow more than 100 laser beams on screen at a time
		if(bullets.size() > 100)
		{
			// delete the oldest laser beam
			if(bullets.front() != NULL) delete bullets.front();
			bullets.pop_front();
		}

		// subtrack one from ammo
		//ammo--;

		// store the time that the laser was fired
		lastFire = SDL_GetTicks();
	}
}

void PlasmaBall::UpdateBullets(double speed_factor, Vector2D turretPosition)
{
	std::list<Projectile*>::iterator it = bullets.begin();
	Plasma *b;

	while(it != bullets.end())
	{
		b = (Plasma*)*it;

		if(b->alive)
		{
			// udpate particle's postion
			b->Update(turretPosition, speed_factor);
			it++;
		}
		else
		{
			// erase particle
			delete b;
			it = bullets.erase(it);
		}		
	}
}

void Plasma::Update(Vector2D turretPosition, double speed_scale)
{	
	if(pos.x < -32767
	|| pos.x > 32767
	|| pos.y < -32767
	|| pos.y > 32767)
	{
		// kill the bullet if it reaches the end of the world
		alive = false;
	}
	else
	{
		//update the particles world position
		pos += (vel * speed_scale);
		Vector2D vec = turretPosition - pos;
		double dist = vec.Length(); // distance from plasma ball to turret
		
		if (dist < 20)		
			frame = 0;		
		else if (dist < 40)		
			frame = 1;
		else 
			frame = 2;
	}
	
}