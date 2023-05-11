#ifndef INC_FLASHLIGHT_H
#define INC_FLASHLIGHT_H

#include "Sprite.h"
#include <math.h>
#include "Vector2D.h"
#include "framecounter.h"
#include <emmintrin.h>

struct PIXEL
{
	BYTE b;
	BYTE g;
	BYTE r;
	BYTE a;
};

class Flashlight
{
public:
	void ShadeLight(SDL_Surface *dest, Sprite *light_map);
	Flashlight();
private:
	Uint32 u;
	Uint32 v;
	Uint32 max_u;
	Uint32 max_v;
	Uint32 du;
	Uint32 dv;
	Uint32 u_ratio;
	Uint32 v_ratio;
	Uint32 u_opposite;
	Uint32 v_opposite;
	Uint32 lmap_sheet_w;
	Uint32 lmap_sheet_h;
	Uint32 row_start;
	Uint32 t_ptr1;
	Uint32 t_ptr2;
	Uint32 shade;
	Uint32 *pixel;
	Uint32 *texel;
};

#endif /* INC_FLASHLIGHT_H */