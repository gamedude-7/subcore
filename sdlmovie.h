#ifndef INC_SDLMOVIE_H
#define INC_SDLMOVIE_H
#include "Definitions.h"
#include "subcoremap.h"
#include <SDL.h>
#include <SDL_ffmpeg.h>
#include <string>
#include "sdlfont.h"

#define BUFFER_SIZE 20 // in audio frames

using std::string;

class MapData
{
public:
	MapData(SubCoreMap *map, string data, string background, string midground, string foreground, int level)
		: map(map), data(data), background(background), midground(midground), foreground(foreground), level(level), loadDone(false), lock(NULL)
	{
		lock = CreateMutex(NULL, FALSE, NULL);
		assert(lock);
	}
	
	~MapData()
	{
		if (lock != NULL)
			CloseHandle(lock);
	}

	bool isMapDone()
	{
		DWORD res = WaitForSingleObject(lock, INFINITE);
		assert(res == WAIT_OBJECT_0);
		bool done = loadDone;
		ReleaseMutex(lock);
		return done;
	}

	void setMapDone()
	{
		DWORD res = WaitForSingleObject(lock, INFINITE);
		assert(res == WAIT_OBJECT_0);
		loadDone = true;
		ReleaseMutex(lock);
	}



	string data;
	string background;
	string midground;
	string foreground;
	int level;
	SubCoreMap *map;

private:
	bool loadDone;

	HANDLE lock;
};

class SDL_Movie
{

public:
	SDL_Movie();
	~SDL_Movie();

	// run a movie
	int Run(SDL_Surface *screen, int x, int y, const char *filename, SubCoreMap *map, MapData *data );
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

#endif /* INC_SDLMOVIE_H */