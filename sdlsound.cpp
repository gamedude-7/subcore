#include "sdlsound.h"

SDLSound::SDLSound()
{
	sound = NULL;
	volume = 0.0f;
	max_dist = 0;
}

SDLSound::SDLSound(std::string filename, float volume)
{
	sound = NULL;
	this->volume = volume;
	max_dist = 0;

	if (Create(filename, volume)<0)
	{
		printf("Mix_LoadWAV: %s\n", Mix_GetError());
	}
}

SDLSound::~SDLSound()
{
	Destroy();
}

int SDLSound::Create(std::string filename, float volume)
{
	int ret = 0;
	
	sound = Mix_LoadWAV(filename.c_str());

	if(sound == NULL)
	{
		ret = -1;
	}

	if(SetVolume(volume) == -1)
	{
		ret = -1;
	}

	return ret;
}

void SDLSound::Destroy()
{
	if(sound != NULL)
	{
		Mix_FreeChunk(sound);
		sound = NULL;
	}
}

int SDLSound::SetVolume(float volume)
{
	int ret = -1;

	if(sound != NULL && volume >= 0.0f && volume <= 1.0f)
	{
		ret = Mix_VolumeChunk(sound, (int)(volume * (float)MIX_MAX_VOLUME));
	}

	return ret;
}

int SDLSound::Play()
{
	int ret = -1;

	if(sound != NULL)
	{
		ret = Mix_PlayChannel(-1, sound, 0);
	}

	return ret;
}

int SDLSound::PlayFor(Uint32 milliseconds)
{
	int ret = -1;

	if(sound != NULL)
	{
		ret = Mix_PlayChannelTimed(-1, sound, -1, milliseconds);
	}

	return ret;
}

int SDLSound::PlayWithFadeFor(Uint32 milliseconds)
{
	int ret = -1;
	if(sound != NULL)
	{
		ret = Mix_FadeInChannel(-1, sound, 0, milliseconds);
	}
	return ret;
}