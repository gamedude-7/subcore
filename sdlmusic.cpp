#include "sdlmusic.h"

SDLMusic::SDLMusic()
{
	music = NULL;
	volume = 0.0f;
}

SDLMusic::SDLMusic(std::string filename, float volume)
{
	music = NULL;
	this->volume = volume;

	if(Create(filename, volume) != 0)
	{
		printf("Mix_LoadWAV: %s\n", Mix_GetError());
		Destroy();
	}
}

SDLMusic::~SDLMusic()
{
	Destroy();
}

int SDLMusic::Create(std::string filename, float volume)
{
	int ret = 0;
	
	if(music != NULL) Destroy();

	music = Mix_LoadMUS(filename.c_str());

	if(music == NULL)
	{
		ret = -1;
	}

	if(SetVolume(volume) == -1)
	{
		ret = -1;
	}

	return ret;
}

void SDLMusic::Destroy()
{
	if(music != NULL)
	{
		Mix_HaltMusic();
		Mix_FreeMusic(music);
		music = NULL;	  
	}
}

int SDLMusic::SetVolume(float volume)
{
	int ret = -1;

	if(music != NULL && volume >= 0.0f && volume <= 1.0f)
	{
		ret = Mix_VolumeMusic((int)(volume * (float)MIX_MAX_VOLUME));
	}

	return ret;
}

int SDLMusic::Play()
{
	int ret = -1;

	if(music != NULL)
	{
		ret = Mix_PlayMusic(music, -1);
	}

	return ret;
}
