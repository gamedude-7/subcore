/*******************************************************************************

Coded By: Nicolas Jinchereau
Last Updated: Nov 1st 2010

FrameCounter: This class implements framerate independent movement of an
object in a game by use of a high performance counter. The FPS of screen and
the FPS of animations can be set separately by parameters in the constructor,
or their associated functions SetTargetFPS() and SetTargetAnimFPS().
RecalcFramerate() must be called once per frame at the end of the loop so that
the class knows how long it took to render the last frame. AdjustValue() must
be called on any value that can affected by framerate before the value is used
as an increment in the game. GetFrameIncrement() can be called at each game
frame to see how many animation frames should be incremented for that game frame.

*******************************************************************************/

#ifndef INC_FRAMECOUNTER_H
#define INC_FRAMECOUNTER_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Windows.h>

class FrameCounter
{
public:
	//FrameCounter();
	FrameCounter(int screen_fps = 30, int animation_fps = 5);
	~FrameCounter();

	void SetTargetFPS(int screen_fps);			/* sets the screen frames per second */
	void SetTargetAnimFPS(int animation_fps);	/* sets the animation frames per second */
	int GetTargetFPS();
	int GetFPS();								/* gets the current framerate */
	void RecalcFramerate();						/* must be called once per frame to recalculate framerate */
	double AdjustValue(double units);			/* adjusts values that are affected by framerate */
	double GetFactor();							/* get the current adjustment factot */
	double InverseAdjustValue(double units);			/* adjusts values that are affected by framerate */
	int GetFrameIncrement();					/* frames to be incremented in animations */

private:
	void Init();
	
	LARGE_INTEGER last_frame_finish;		/* the time time the last frame finished */
	LARGE_INTEGER target_frame_len;			/* ideal time it should take to render one frame */
	LARGE_INTEGER target_anim_frame_len;	/* ideal time it should take to animate one frame */
	LARGE_INTEGER frame_len;				/* time it took to render the last frame */
	LARGE_INTEGER frequency;				/* the performance counter's ticks/second */
	LARGE_INTEGER tmp;						/* extra variable for calculations */
	LARGE_INTEGER last_animate;				/* the last time that animations were incremented */
	LARGE_INTEGER t_since_animate;			/* time since animations were incremented */
	int inc_frames;							/* animation frames that should be incremented */
	LARGE_INTEGER last_fps_calc;			/* last time the fps was calculated */
	int target_fps;
	int fps;								/* holds the screen's frames per second*/

	double factor;	/* values are multiplied by this factor to keep things moving at the right speed */
};
#endif /* INC_FRAMECOUNTER_H */