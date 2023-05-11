/*
Author: Ben Pesowsky, 77253, benjamin.pesowsky@rcc.yorkvilleu.ca
Created: January 16, 2010
Update: January 16, 2010

Title: Sub Core Animation Overlay Class Defintion
Description: Plays an animation on top of the current screen, and pauses game while doing so
Discussion: N/A
*/

#include "AnimationOverlay.h"

AnimationOverlay::AnimationOverlay()
{
	
}

AnimationOverlay::~AnimationOverlay()
{

}

int AnimationOverlay::Run(SDL_Surface *screen, Sprite *sprite, int sx, int sy, int start_frame, int end_frame, int screenFPS, int animFPS)
{
	int retval = 0;
	int thisFrame;
	bool animDone = false;

	SDL_Surface *underlay;
	SDL_Event Event;
	
	sprite->setPosition(sx, sy);

	if (screen != NULL && sprite != NULL)
	{
		// to show the old game screen underneath
		underlay = SDL_ConvertSurface(screen, screen->format, SDL_SWSURFACE);

		FrameCounter fCounter(screenFPS, animFPS); // for pacing the animation
		
		if (underlay != NULL)
		{
			sprite->setCurrentFrame(start_frame);
			thisFrame = start_frame;

			// get input, check for exit
			while(animDone == false && thisFrame < end_frame)
			{
				SDL_PollEvent(&Event);
				switch(Event.type)
				{
					// if the X is pressed
					case SDL_QUIT:
					{
						retval = EXIT_GAME;
						animDone = true;
						break;
					}
				}

				// draw the underlay
				SDL_BlitSurface(underlay, &underlay->clip_rect, screen, &screen->clip_rect);

				// draw the animation frame
				sprite->Draw(screen);

				// refresh the screen
				SDL_Flip(screen);

				// animate to next frame. GetFrameIncrement() will return how many frames to animate base
				// on the framerate calculations. If it is not time to animate yet based on the framerate
				// that it was initialized with for animations, this function will return 0.
				int frames = fCounter.GetFrameIncrement();
				thisFrame += frames;

				if(thisFrame >= end_frame)
				{
					animDone = true;
				}

				// set the sprite to the right frame
				sprite->setCurrentFrame(thisFrame);

				// call this each frame
				fCounter.RecalcFramerate();
			}
		}
		else
		{
			retval = DEFAULT;
		}
	}
	else
	{
		retval = DEFAULT;
	}
	
	return retval;
}