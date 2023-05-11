#ifndef INC_SDLFFMOVIE_H
#define INC_SDLFFMOVIE_H
#include "Definitions.h"
#include <SDL.h>
#include <SDL_ffmpeg.h>

#define BUFFER_SIZE 20 // in audio frames

class SDL_FFMovie
{

public:
	SDL_FFMovie();
	~SDL_FFMovie();

	// run a movie
	int Run(SDL_Surface *screen, int x, int y, const char *filename);
	bool movieDone;

private:

	// get the current time of the playing movie
	int64_t GetTimestamp();

	// create a buffer for audio frames
	SDL_ffmpegAudioFrame **audioFrame;

	// the frame used for drawing the current movie
	SDL_ffmpegVideoFrame *videoFrame;

	// the movie file
	SDL_ffmpegFile *movie;

	/* use a mutex to prevent errors due to multithreading */
	SDL_mutex *mutex;
	
	// the width and height of the current movie
	int movie_w;
	int movie_h;

	// start time and position of the current movie
	int64_t timestamp;
	int64_t movStart;

	// callback for SDL audio playback
	static void AudioCallback(void *data, Uint8 *stream, int length);
	void ThisAudioCallback(void *data, Uint8 *stream, int length);

	void Cleanup();


};

#endif /* INC_SDLFFMOVIE_H */