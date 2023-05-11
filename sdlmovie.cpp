#include "sdlmovie.h"


DWORD WINAPI MapLoader(LPVOID Data)
{
	MapData *data = (MapData*)Data;
	int ret = 0;

	assert(data->map->LoadMapData((char*)data->data.c_str(), data->level) == true);
	assert(data->map->LoadMapBackground((char*)data->background.c_str()) == true);
	assert(data->map->LoadMapMidground((char*)data->midground.c_str()) == true);
	assert(data->map->LoadMapForeground((char*)data->foreground.c_str()) == true);

	data->setMapDone();

	return((DWORD)data);
}

int SDL_Movie::Run(SDL_Surface *screen, int x, int y, const char *filename, SubCoreMap *map, MapData *data)
{
	 
	HANDLE thread1 = CreateThread(NULL, 0, MapLoader, data, 0, NULL);

	// open the mpeg file
	movie = SDL_ffmpegOpen(filename);
	if(movie == NULL)
	{
		fprintf(stderr, "could not open %s: %s\n", filename, SDL_ffmpegGetError());
		return -1;
	}
	
	// create a mutex for the movie data
	mutex = SDL_CreateMutex();

	// select the first audio and video streams from the mpeg
	SDL_ffmpegSelectAudioStream(movie, 0);
	SDL_ffmpegSelectVideoStream(movie, 0);

	// retrieve the audio format of the movie
	SDL_AudioSpec specs = SDL_ffmpegGetAudioSpec(movie, 512, AudioCallback);
	specs.userdata = this; // pass "this" to the audio callback

	// retrieve the video sizeo of the movie
    SDL_ffmpegGetVideoSize(movie, &movie_w, &movie_h);

	// create a video frame to blit to the screen
	videoFrame = SDL_ffmpegCreateVideoFrame();
	videoFrame->surface = SDL_CreateRGBSurface(0, movie_w, movie_h, 24, 0x0000FF, 0x00FF00, 0xFF0000, 0);

	// create the source rectangle
	SDL_Rect src_rect = {0, 0 ,movie_w, movie_h};
	SDL_Rect dst_rect = {x, y ,movie_w, movie_h};

	if(SDL_ffmpegValidAudio(movie))
	{
		// open the audio device
        if(SDL_OpenAudio(&specs, 0) != 0)
        {
            fprintf(stderr, "Couldn't open audio: %s\n", SDL_GetError());
			Cleanup();
            return -1;
        }
		
        // calculate the audio frame size (2 bytes per sample)
        int frameSize = specs.channels * specs.samples * 2;

		// allocate the audio buffer
		audioFrame = new SDL_ffmpegAudioFrame*[BUFFER_SIZE];

		//create and fill the audio buffer
		for(int i = 0; i < BUFFER_SIZE; i++)
		{
			audioFrame[i] = SDL_ffmpegCreateAudioFrame(movie, frameSize);
			
            if(audioFrame[i] == NULL)
            {
                Cleanup();
				return -1;
            }

			SDL_ffmpegGetAudioFrame(movie, audioFrame[i]);
		}

		// unpause audio so the buffer starts being read.
		SDL_PauseAudio(0);
		
		// store the time at which the movie started playing
		movStart = SDL_GetTicks();
	}

	SDL_Event Event;
	movieDone = false;

	SDL_Color clr = {255, 255, 255};

	SDLFont font;
	font.Create("arial.ttf", 10, clr);

	while(movieDone == false)
	{
		/*Uint8 *keys = SDL_GetKeyState(NULL);
		if(keys[SDLK_ESCAPE])
			movieDone = true;*/
		// handle keyboard and mouse input
		
		while (SDL_PollEvent(&Event))
        {
			switch(Event.type)
			{
				case SDL_MOUSEMOTION:
					//movieDone = true;
					break;
				/*case SDL_MOUSEBUTTONUP:
					movieDone = true;
					break;*/
				case SDL_KEYUP:
					//movieDone = true;
					switch(Event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							if(data->isMapDone() == true)
								movieDone = true;
							// to prevent pause menu to come up
							/*clock_t startTime = clock();	
							clock_t endTime = clock();*/
							/*while ( (endTime - startTime) < (1 * CLOCKS_PER_SEC) )
							{
								endTime = clock();
							}*/
					}
					break;
				case SDL_QUIT:
					if(data->isMapDone() == true)
						movieDone = true;
					break;
			}
		}

		// fill up the audio buffer if neccessary
		if(SDL_ffmpegValidAudio(movie))
		{
			SDL_LockMutex(mutex);

            for(int i = 0; i < BUFFER_SIZE; i++)
            {
                // check if frame is empty
                if(audioFrame[i]->size == 0)
                {
                    // fill frame with new data
                    SDL_ffmpegGetAudioFrame(movie, audioFrame[i]);
                }
            }

			SDL_UnlockMutex(mutex);
		}

		// draw the video frame
		if(videoFrame)
		{
			// if the current frame has expired, get a new one
			if(videoFrame->pts < GetTimestamp())
			{
				SDL_ffmpegGetVideoFrame(movie, videoFrame);
			}

			// draw the current frame to the screen
			if(videoFrame->surface != NULL)
			{
				SDL_FillRect(screen, 0, 0);
				SDL_BlitSurface(videoFrame->surface, &src_rect, screen, &dst_rect);
				
				if(data->isMapDone() == true)
					font.PrintText("Press esc key to continue...", 630, 553, screen);

				SDL_Flip(screen);
			}

			// exit if this is the last frame

			if(videoFrame->last)
			{
				movieDone = true;
			}
		}
	}

	while(data->isMapDone() == false){}

	CloseHandle(thread1);

	Cleanup();

	return 0;
}

void SDL_Movie::AudioCallback(void *data, Uint8 *stream, int length)
{
	((SDL_Movie*)data)->ThisAudioCallback(NULL, stream, length);
}

void SDL_Movie::ThisAudioCallback(void *data, Uint8 *stream, int length)
{
	// lock mutex, so audioFrame[] will not be changed from another thread
	SDL_LockMutex( mutex );

	if(audioFrame[0]->size == length)
	{
		// update timestamp
		timestamp = audioFrame[0]->pts;

		// copy one frame from the buffer to the stream
		memcpy(stream, audioFrame[0]->buffer, audioFrame[0]->size);

		// mark the frame as used
		audioFrame[0]->size = 0;

		// move the empty frame to the end of the buffer
		SDL_ffmpegAudioFrame *f = audioFrame[0];
		for(int i = 1; i < BUFFER_SIZE; i++ )
		{
			audioFrame[i - 1] = audioFrame[i];
		}

		audioFrame[BUFFER_SIZE - 1] = f;
	}
	else
	{
		// no frames available
		memset(stream, 0, length);
	}
	
	SDL_UnlockMutex( mutex );
}

int64_t SDL_Movie::GetTimestamp()
{
	// return the position that the current movie should be at
	if(SDL_ffmpegValidAudio(movie))
	{
		return timestamp;
	}
	else if(SDL_ffmpegValidVideo(movie))
	{
		return SDL_GetTicks() - movStart;
	}

	return 0;
}

void SDL_Movie::Cleanup()
{
	// free the movie file
	if(movie != NULL)
	{
		SDL_ffmpegFree(movie);
		movie = NULL;
	}

	// stop any audio playback
	if(SDL_ffmpegValidAudio(movie))
	{
		SDL_PauseAudio(1);
	}

	SDL_CloseAudio();

	// free all audio frames and delete the buffer
    if(audioFrame != NULL)
	{
		for(int i = 0; i < BUFFER_SIZE; i++)
		{
			if(audioFrame[i] != NULL)
			{
				SDL_ffmpegFreeAudioFrame(audioFrame[i]);
			}
		}
		
		delete [] audioFrame;
		audioFrame = NULL;
	}

	// free video frame
	if(videoFrame != NULL)
	{
		SDL_ffmpegFreeVideoFrame(videoFrame);
		videoFrame = NULL;
	}
	
	// destroy the mutex
	if(mutex != NULL)
	{
		SDL_DestroyMutex(mutex);
		mutex = NULL;
	}

	movie_w = 0;
	movie_h = 0;

	timestamp = 0;
	movStart = 0;
}

SDL_Movie::SDL_Movie()
{
	audioFrame = NULL;
	videoFrame = NULL;
	movie = NULL;
	mutex = NULL;
	movie_w = 0;
	movie_h = 0;
	timestamp = 0;
	movStart = 0;
}

SDL_Movie::~SDL_Movie()
{

}