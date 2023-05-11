#include "menu.h"

/****************************
*         SDLButton         *
****************************/

SDLButton::SDLButton()
{
	Clear();
}

SDLButton::SDLButton(const char *btn_image, const char *btn_hot_image, Sint16 x, Sint16 y, int ID)
{
	Clear();
	Initialize(btn_image, btn_hot_image, x, y, ID);
}

int SDLButton::Initialize(const char *btn_image, const char *btn_hot_image, Sint16 x, Sint16 y, int ID)
{
	int ret = -1;

	if(LoadImage(btn_image, btn_hot_image) == 0)
	{
		SetPosition(x, y);
		SetID(ID);
		ret = 0;
	}

	return ret;
}

void SDLButton::Clear()
{
	button_rect.x = 0;
	button_rect.y = 0;
	button_rect.w = 0;
	button_rect.h = 0;
	button_id = 0;
	button_image = NULL;
	button_image_hot = NULL;
	isHot = false;
}

SDLButton::~SDLButton()
{
	if(button_image) delete button_image;
	button_image = NULL;

	if(button_image_hot) delete button_image_hot;
	button_image_hot = NULL;
}

int SDLButton::LoadImage(const char *image, const char *image_hot)
{
	int ret = -1;

	//load the new button image from file
	if(image != NULL)
	{
		button_image = new Sprite;
		if(button_image->Init(image, button_rect.x, button_rect.y) == 0)
		{
			//set button size if image was loaded successfully
			button_rect.w = button_image->rect.w;
			button_rect.h = button_image->rect.h;
			ret = 0;
		}

		if(ret == 0)
		{
			//load the hot button image from file if it exists
			if(image_hot != NULL)
			{
				button_image_hot = new Sprite;
				if(button_image_hot->Init(image_hot, button_rect.x, button_rect.y) != 0)
				{
					//clear resources on failure
					delete button_image_hot;
					button_image_hot = NULL;
					ret = -1;
				}
			}
		}
		else
		{
			//clear resources on failure
			delete button_image;
			button_image = NULL;
		}
	}

	return ret;
}

void SDLButton::SetPosition(Sint16 x, Sint16 y)
{
	//set the screen position of the button
	if(button_image != NULL)
	{
		button_image->setPosition(x, y);
		
		if(button_image_hot != NULL)
			button_image_hot->setPosition(x, y);

		button_rect.x = x;
		button_rect.y = y;
	}
}

void SDLButton::SetID(int ID)
{
	button_id = ID;
}

int SDLButton::GetID()
{
	return button_id;
}

void SDLButton::Draw(SDL_Surface *screen)
{
	if(button_image != NULL)
	{
		// if there is a hot button image, and the button is hot, draw hot state.
		if(isHot == true && button_image_hot != NULL)
		{
			button_image_hot->Draw(screen);
		}
		else // draw default button state
		{
			button_image->Draw(screen);
		}
	}
}

bool SDLButton::HitTest(int x, int y)
{
	// check if the given coordinate is inside the button's screen rectangle
	if(x >= (Uint16)(button_rect.x)
	&& x <= (Uint16)(button_rect.x + button_rect.w)
	&& y >= (Uint16)(button_rect.y)
	&& y <= (Uint16)(button_rect.y + button_rect.h))
	{
		return true;
	}

	return false;
}

void SDLButton::HotTrack(int x, int y)
{
	// check if the given coordinate is inside the button's screen rectangle
	if(x >= (Uint16)(button_rect.x)
	&& x <= (Uint16)(button_rect.x + button_rect.w)
	&& y >= (Uint16)(button_rect.y)
	&& y <= (Uint16)(button_rect.y + button_rect.h))
	{
		isHot = true;
	}
	else
	{
		isHot = false;
	}
}

/****************************
*          SDLMenu          *
****************************/

SDLMenu::SDLMenu()
{
	music = NULL;
	background = NULL;
	underlay = NULL;
}

SDLMenu::SDLMenu(const char *bg_image)
{
	music = NULL;
	background = NULL;
	LoadBackground(bg_image);
	underlay = NULL;
}

SDLMenu::~SDLMenu()
{
	// delete the background image
	if(background != NULL)
	{
		delete background;
		background = NULL;
	}

	//delete all the buttons
	while(!buttons.empty())
	{
		if(buttons.back() != NULL)
		{
			delete buttons.back();
		}
		buttons.pop_back();
	}
}

int SDLMenu::LoadBackground(const char *bg_image, int x, int y)
{
	int ret = 0;

	if(background != NULL) delete background;

	// load the background image for the menu
	background = new Sprite;
	if(background->Init(bg_image, x, y) != 0)
	{
		delete background;
		background = NULL;
		ret = -1;
	}
	
	return ret;
}

int SDLMenu::AddButton(const char *btn_image, const char *btn_image_hot, Sint16 x, Sint16 y, int ID)
{
	int ret = -1;

	SDLButton *btn = new SDLButton;

	if(btn->Initialize(btn_image, btn_image_hot, x, y, ID) == 0)
	{
		ret = 0;
		buttons.push_back(btn); // push the pointer to the new button onto the vector
	}
	else
	{
		delete btn;
	}
		
	return ret;
}

int SDLMenu::Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music) // returns the ID of the button that was clicked
{
	int ret =  -1;

	bool menudone = false;

	if(use_underlay == true)
	{
		underlay = SDL_ConvertSurface(screen, screen->format, SDL_SWSURFACE);
	}

	if(play_music == true)
	{
		if(LoadAudio() == 0)
		{
			music->Play();
		}
	}

	while(!menudone)
	{
		// get all mouse and keyboard input for the menu //
		SDL_Event Event;
		while(SDL_PollEvent(&Event) && !menudone)
		{
			switch(Event.type)
			{
				case SDL_MOUSEBUTTONUP:
				{
					int id = HitTest(Event.motion.x, Event.motion.y);

					// If a button was clicked, return the id of the button.
					if(id != 0xFFFFFFFF)
					{
						ret = id;
						menudone = true;
					}
					break;
				}
				case SDL_MOUSEMOTION:
				{
					// tell all the menu's buttons where the mouse is
					HotTrack(Event.motion.x, Event.motion.y);
					break;
				}
				case SDL_KEYUP:
				{
					switch(Event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							if(allow_escape == true)
							{
								ret = -1;
								menudone = true;
							}
							break;
					}
					break;
				}
				case SDL_QUIT:
				{
					ret = EXIT_GAME;
					menudone = true;
					break;
				}
			}
		}
		
		// draw the menu to the screen //
		Draw(screen);
	}

	if(underlay != NULL)
	{
		SDL_FreeSurface(underlay);
	}

	if(play_music == true)
	{
		UnloadAudio();
	}

	return ret;
}

void SDLMenu::Draw(SDL_Surface *screen)
{
	//clear the screen before drawing
	SDL_FillRect(screen, 0, 0);

	if(underlay != NULL)
	{
		SDL_BlitSurface(underlay, &underlay->clip_rect, screen, &screen->clip_rect);
	}

	background->Draw(screen);
	
	for(Uint16 i = 0; i < buttons.size(); i++)
	{
		buttons[i]->Draw(screen);
	}

	SDL_Flip(screen);
}

// check ALL buttons on this menu to see if any of them were clicked
int SDLMenu::HitTest(Uint16 x, Uint16 y)
{
	for(Uint16 i = 0; i < buttons.size(); i++)
	{
		if(buttons[i]->HitTest(x, y) == true)
		{
			return buttons[i]->GetID();
		}
	}

	// no button clicked
	return 0xFFFFFFFF; // some ginormous number that will probably never be used
}

// tell all the buttons where the mouse is
void SDLMenu::HotTrack(int x, int y)
{
	for(Uint16 i = 0; i < buttons.size(); i++)
	{
		buttons[i]->HotTrack(x, y);
	}
}

int SDLMenu::LoadAudio()
{
	int ret = 0;

	// load menu music

	if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) == 0)
	{
		music = new SDLMusic;
		const char *fn_music = "Sounds/Deepsville_TNL_FNL2.mp3";
		if(music->Create(fn_music) != 0)
		{
			fprintf(stderr, "Could not load music file \"%s\": %s\n", fn_music, Mix_GetError());
			ret = -1;
		}
	}
	else
	{
		fprintf(stderr, "Unable to open audio: %s\n", Mix_GetError());
		ret = -1;
	}

	if(ret != 0)
	{
		UnloadAudio();
	}

	return ret;
}

void SDLMenu::UnloadAudio()
{
	if(music != NULL)
	{
		delete music;
		music = NULL;
	}

	Mix_CloseAudio();
}