#ifndef INC_MENU_H
#define INC_MENU_H

#include "Definitions.h"
#include "Sprite.h"
#include "sdlmusic.h"
#include <vector>
#include "sdlfont.h"

class SDLButton
{
public:
	SDLButton();
	SDLButton(const char *btn_image, const char *btn_hot_image, Sint16 x, Sint16 y, int ID);
	~SDLButton();

	// load the button image, and set it's position and ID
	int Initialize(const char *btn_image, const char *btn_hot_image, Sint16 x, Sint16 y, int ID);

	// load the button image
	int LoadImage(const char *image, const char *image_hot);

	// set the screen position of the button
	void SetPosition(Sint16 x, Sint16 y);

	// set the ID of the button
	void SetID(int ID);

	// get the ID of the button
	int GetID();
	
	// Draw the button to its current screen coordinates
	void Draw(SDL_Surface *screen);

	// check if a given coordinate is inside the button's rectangle
	bool HitTest(int x, int y);

	// tell this button where the mouse is
	void HotTrack(int x, int y);
	
private:
	void Clear();

	SDL_Rect button_rect;
	Sprite *button_image;
	Sprite *button_image_hot;
	int button_id; // set this to the new game mode
	bool isHot;
};


class SDLMenu
{
public:

	SDLMenu();
	SDLMenu(const char *bg_image);
	~SDLMenu();

	// load the background image for the menu
	int LoadBackground(const char *bg_image, int x = 0, int y = 0);

	// add a button to the menu. ID should be the game mode that the button invokes.
	int AddButton(const char *btn_image, const char *btn_image_hot, Sint16 x, Sint16 y, int ID);

	// run the menu and return the ID of the button
	// that was clicked, or -1 if escape was pressed.
	virtual int Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music);

	// draw the entire menu to the screen
	virtual void Draw(SDL_Surface *screen);

	// check ALL buttons on this menu to see if any of them were clicked
	int HitTest(Uint16 x, Uint16 y);

	// tell all the buttons where the mouse is
	void HotTrack(int x, int y);

protected:	

	SDLMusic *music;

	std::vector<SDLButton*> buttons;
	Sprite *background;
	SDL_Surface *underlay;
	
	int LoadAudio();
	void UnloadAudio();

	void Clear();
};

#endif /* INC_MENU_H */