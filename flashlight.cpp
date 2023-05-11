#include "flashlight.h"

Flashlight::Flashlight()
{

}

void Flashlight::ShadeLight(SDL_Surface *dest, Sprite *light_map)
{
	/* this algorithm will have to be adjusted to be used at a different resolution */
	if(dest->w != 800 || dest->h != 600) return;

	max_u = ((light_map->rect.w - 1) << 8) - 64;
	max_v = ((light_map->rect.h - 1) << 8);

	du = (Uint32)( (light_map->rect.w << 8) / dest->w ); /* fixed point << 8 */
	dv = (Uint32)( (light_map->rect.h << 8) / dest->h ); /* fixed point << 8 */

	texel = (Uint32*)light_map->image->pixels;
	pixel = (Uint32*)dest->pixels;

	lmap_sheet_w = (Uint32)light_map->image->w;
	lmap_sheet_h = (Uint32)light_map->image->h;

	v = 0;

	SDL_LockSurface(dest);

	while(v < max_v)
	{
		row_start = ((((v & 0xFF00) >> 8) + light_map->rect.y) * lmap_sheet_w) + light_map->rect.x;

		v_ratio = v & 0xFF;
		v_opposite = 0xFF - v_ratio;
		
		u = 0;

		while(u < max_u)
		{
			u_ratio = u & 0xFF;
			u_opposite = 0xFF - u_ratio;

			t_ptr1 = (u >> 8) + row_start;

			shade = ((((texel[t_ptr1] & 0xFF) * u_opposite) + ((texel[t_ptr1 + 1] & 0xFF) * u_ratio)) * v_opposite
					 + (((texel[t_ptr1 + lmap_sheet_w] & 0xFF) * u_opposite) + ((texel[t_ptr1 + lmap_sheet_w + 1] & 0xFF) * u_ratio)) * v_ratio) >> 16;

			*pixel = ((*pixel) & 0xFF000000)
					| ((((*pixel) & 0x00FF00FF) * shade) >> 8) & 0x00FF00FF
					| ((((*pixel) & 0x0000FF00) * shade) >> 8) & 0x0000FF00;

			pixel++;
			u += du;
		}
		v += dv;
	}

	SDL_UnlockSurface(dest);

}