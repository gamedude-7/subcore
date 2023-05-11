#include "framecounter.h"

FrameCounter::FrameCounter(int screen_fps, int animation_fps)
{
	Init();

	/* screen is set to 30 fps by default */
	SetTargetFPS(screen_fps);

	/* animations are set to 5 fps by default */
	SetTargetAnimFPS(animation_fps);

	RecalcFramerate();

	inc_frames = 0;
	factor = 1.0;
}

void FrameCounter::Init()
{
	last_frame_finish.QuadPart = 0;
	target_frame_len.QuadPart = 0;
	frame_len.QuadPart = 0;
	tmp.QuadPart = 0;
	t_since_animate.QuadPart = 0;
	last_animate.QuadPart = 0;
	last_fps_calc.QuadPart = 0;
	fps = 0;
	target_fps = 0;

	/* get the counter's ticks per second */
	QueryPerformanceFrequency(&frequency);
}

FrameCounter::~FrameCounter()
{
}

void FrameCounter::SetTargetFPS(int screen_fps)
{
	/* get the frame length in performance counter ticks per second */
	target_fps = screen_fps;
	target_frame_len.QuadPart = frequency.QuadPart / (unsigned long long)screen_fps;
}

void FrameCounter::SetTargetAnimFPS(int animation_fps)
{
	/* get the animation frame length in performance counter ticks per second */
	target_anim_frame_len.QuadPart = frequency.QuadPart / animation_fps;
}

double FrameCounter::AdjustValue(double units)
{
	/* adjust the units to conpensate for changes in framerate */
	return units * factor;
}

double FrameCounter::GetFactor()
{
	// return the current adjustment factor
	return factor;
}

double FrameCounter::InverseAdjustValue(double units)
{
	/* adjust the units to conpensate for changes in framerate */
	return units / factor;
}
void FrameCounter::RecalcFramerate()
{
	/* get the current tick count */
	QueryPerformanceCounter(&tmp);
	
	/* find out how long the last frame took to render */
	frame_len.QuadPart = tmp.QuadPart - last_frame_finish.QuadPart;

	/* caluculate the factor for keeping the objects moving at the right speed */
	factor = (double)frame_len.QuadPart / (double)target_frame_len.QuadPart;

	/* store the tick count of the time that this frame finished */
	last_frame_finish.QuadPart = tmp.QuadPart;

	/* calculate the time since the animation frames were last incremented */
	t_since_animate.QuadPart = tmp.QuadPart - last_animate.QuadPart;

	/* update the number of frames that should be animated if it has been long enough */
	if(t_since_animate.QuadPart >= target_anim_frame_len.QuadPart)
	{
		inc_frames += (int)(t_since_animate.QuadPart / target_anim_frame_len.QuadPart);
		last_animate.QuadPart = tmp.QuadPart;
	}

	/* update the screen's frames per second */
	if(tmp.QuadPart - last_fps_calc.QuadPart > frequency.QuadPart)
	{
		fps = (int)(frequency.QuadPart / frame_len.QuadPart);
		last_fps_calc.QuadPart = tmp.QuadPart;
	}
}

int FrameCounter::GetTargetFPS()
{
	return target_fps;
}

int FrameCounter::GetFPS()
{
	return fps;
}

int FrameCounter::GetFrameIncrement()
{
	/* return the number of animation frames that should be
	   incremented	zero out the value */
	int inc_ret = inc_frames;
	inc_frames = 0;
	return inc_ret;
}