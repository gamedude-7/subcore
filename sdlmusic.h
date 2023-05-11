#ifndef INC_SDLMUSIC_H
#define INC_SDLMUSIC_H

#include <string>
#include <SDL.h>
#include <SDL_mixer.h>


class SDLMusic
{
public:
	SDLMusic();
	SDLMusic(std::string filename, float volume = 1.0f);
	~SDLMusic();

	int Create(std::string filename, float volume = 1.0f);
	void Destroy();

	int SetVolume(float volume = 1.0f);
	int Play();

private:
	Mix_Music *music;
	
	float volume;

};

#endif /* INC_SDLMUSIC_H */