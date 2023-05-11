#ifndef INC_CURRENT_H
#define INC_CURRENT_H

#include "Definitions.h"
#include "Particle.h"

class Current
{
public:
	Current(Vector2D &bubble_source, Vector2D &current_center);
	~Current();

	void Spawn(Sprite *s, SDL_Surface *screen);
	void Draw(int offset_x, int offset_y);
	void Update(float speed_scale);

	Vector2D GetVelocity();
	Vector2D GetCenter();
	Vector2D GetSource();
private:
	ParticleSystem *current;
	Vector2D source;
	Vector2D center;
	Vector2D velocity;
	Vector2D bubble_velocity;
};

#endif /* INC_CURRENT_H */