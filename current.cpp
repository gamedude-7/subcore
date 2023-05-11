#include "current.h"

Current::Current(Vector2D &bubble_source, Vector2D &current_center)
{
	current = new ParticleSystem(1000, 50);

	source = bubble_source;
	center = current_center;
	
	velocity = center - source;
	velocity.Normalize();
	
	bubble_velocity = velocity * 0.2;
}

Current::~Current()
{
	delete current;
}

void Current::Spawn(Sprite *s, SDL_Surface *screen)
{
	current->Generate(s, screen, (float)source.x, (float)source.y, 1, (float)bubble_velocity.x, (float)bubble_velocity.y, 2.0f);
}

void Current::Draw(int offset_x, int offset_y)
{
	current->Draw(offset_x, offset_y);
}

void Current::Update(float speed_scale)
{
	current->Update(speed_scale);
}

Vector2D Current::GetVelocity()
{
	return velocity;
}

Vector2D Current::GetCenter()
{
	return center;
}

Vector2D Current::GetSource()
{
	return source;
}