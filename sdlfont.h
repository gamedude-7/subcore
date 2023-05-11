#ifndef INC_SDLFONT_H
#define INC_SDLFONT_H

#include <string>
#include "Definitions.h"

#define PT_NONE 0
#define PT_LEFT 1<<1
#define PT_RIGHT 1<<2
#define PT_TOP 1<<3
#define PT_BOTTOM 1<<4
#define PT_CENTER 1<<5
#define PT_VCENTER 1<<6
#define PT_SMALLLCAPS 1<<7

class SDLFont
{
private:
	
	bool initialized;

	SDL_Color font_color;
	int font_size;
	std::string font_name;
	int font_style;

	TTF_Font *font;
	SDL_Surface *sf_text;
	
	SDL_Rect rc_src;
	SDL_Rect rc_dest;

	void Clear();

public:
	
	SDLFont();
	SDLFont(std::string filename, int ptsize, SDL_Color &fontcolor, int style = TTF_STYLE_NORMAL);
	~SDLFont();

	
	int Create(std::string filename, int ptsize, SDL_Color &fontcolor, int style = TTF_STYLE_NORMAL);
	int SetFontSize(int ptsize);
	int SetFontFace(std::string filename);
	int SetFontColor(SDL_Color color);

	void Destroy();
	bool Initialized();
	operator TTF_Font*() {return font;}

	int PrintText(std::string text, int x, int y, SDL_Surface *dest);
	int PrintText(std::string text, SDL_Surface *dest, SDL_Rect *dst_rect = NULL, int flags = PT_NONE);

};

#endif /* INC_SDLFONT_H */