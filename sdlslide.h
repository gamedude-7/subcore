#ifndef INC_SDL_SLIDE
#define INC_SDL_SLIDE

#include "Definitions.h"
#include "Sprite.h"

class SDLSlide
{
public:
	SDLSlide();
	SDLSlide(const char *filename);
	~SDLSlide();

	int LoadImage(const char *filename);
	int DisplayFor(Uint32 time_ms, SDL_Surface *screen);
	int DisplayOnce(SDL_Surface *screen);

private:

	Sprite *image;

};


#endif /* INC_SDL_SLIDE */