#include "sdlslide.h"
SDLSlide::SDLSlide(const char *filename)
{
	image = NULL;
	LoadImage(filename);
}

SDLSlide::SDLSlide()
{
	image = NULL;
}

SDLSlide::~SDLSlide()
{
	if(image != NULL) delete image;
}

int SDLSlide::LoadImage(const char *filename)
{
	image = new Sprite;
	return image->Init(filename, 0, 0);
}

int SDLSlide::DisplayFor(Uint32 time_ms, SDL_Surface *screen)
{
	int ret = -1;

	if(image != NULL)
	{
		// center the image on the screen
		int x = (screen->w / 2) - (image->rect.w / 2);
		int y = (screen->h / 2) - (image->rect.h / 2);

		image->setPosition(x, y);

		//start the counter
		Uint32 ticks = SDL_GetTicks();

		bool doneSlide = false;

		// fill the screen with black
		SDL_FillRect(screen, NULL, 0);

		// draw the image
		image->Draw(screen);

		// refresh the screen
		SDL_Flip(screen);

		while(doneSlide == false)
		{
			// exit if this slide has shown long enough
			if(SDL_GetTicks() - ticks >= time_ms)
			{
				doneSlide = true;
			}

			// exit if a key is pressed
			SDL_Event Event;
			while(SDL_PollEvent(&Event) && doneSlide == false)
			{
				switch(Event.type)
				{
					case SDL_KEYUP:
					{
						if(Event.key.keysym.sym == SDLK_ESCAPE)
						{
							case SDLK_ESCAPE:
								ret = -1;
								doneSlide = true;
								break;
						}
						break;
					}
					case SDL_QUIT:
					{
						ret = EXIT_GAME;
						doneSlide = true;
						break;
					}
				}
			}
		}
	}

	return ret;
}

int SDLSlide::DisplayOnce(SDL_Surface *screen)
{
	int ret = -1;

	if(image != NULL)
	{
		// center the image on the screen
		int x = (screen->w / 2) - (image->rect.w / 2);
		int y = (screen->h / 2) - (image->rect.h / 2);

		image->setPosition(x, y);

		//start the counter
		Uint32 ticks = SDL_GetTicks();

		bool doneSlide = false;

		// fill the screen with black
		SDL_FillRect(screen, NULL, 0);

		// draw the image
		image->Draw(screen);

		// refresh the screen
		SDL_Flip(screen);
	}

	return 0;
}