/*
Author: Ben Pesowsky, 77253, benjamin.pesowsky@rcc.yorkvilleu.ca
Created: January 16, 2010
Update: January 16, 2010

Title: Sub Core Animation Overlay Class Declaration
Description: Plays an animation on top of the current screen, and pauses game while doing so
Discussion: N/A
*/

#ifndef ANIMATION_OVERLAY_H
#define ANIMATION_OVERLAY_H

#include "Definitions.h"
#include "framecounter.h"
#include "Sprite.h"

class AnimationOverlay
{
public:

	AnimationOverlay();
	~AnimationOverlay();

	int Run(SDL_Surface *screen, Sprite *sprite, int sx, int sy, int start_frame, int end_frame, int screenFPS, int animFPS);
};

#endif