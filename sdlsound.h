#ifndef INC_SDLSOUND_H
#define INC_SDLSOUND_H

#include <SDL.h>
#include <SDL_mixer.h>
#include <string>

class SDLSound
{
public:
	SDLSound();
	SDLSound(std::string filename, float volume = 1.0f);
	~SDLSound();

	int Create(std::string filename, float volume = 1.0f);
	void Destroy();

	int SetVolume(float volume = 1.0f);
	int Play();
	int PlayFor(Uint32 milliseconds);
	int PlayWithFadeFor(Uint32 milliseconds);	

private:
	Mix_Chunk *sound;

	float volume;
	int max_dist;
};

#endif /* INC_SDLSOUND_H */