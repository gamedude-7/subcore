#include "sdlfont.h"

SDLFont::SDLFont()
{
	Clear();
}

SDLFont::SDLFont(std::string filename, int ptsize, SDL_Color &fontcolor, int style)
{
	Clear();
	Create(filename, ptsize, fontcolor, style);
}

SDLFont::~SDLFont()
{
	Destroy();
}

void SDLFont::Clear()
{
	font = NULL;
	sf_text = NULL;
	initialized = false;
	memset(&rc_src, 0, sizeof(SDL_Rect));
	memset(&rc_dest, 0, sizeof(SDL_Rect));
	memset(&font_color, 0, sizeof(SDL_Rect));
	font_size = 0;
	font_name = "";
	font_style = 0;
}

void SDLFont::Destroy()
{
	if(font != NULL) TTF_CloseFont(font);
	if(sf_text != NULL)	SDL_FreeSurface(sf_text);

	Clear();
}

/*	TTF_STYLE_NORMAL = 0x00,
	TTF_STYLE_BOLD = 0x01,
	TTF_STYLE_ITALIC = 0x02,
	TTF_STYLE_UNDERLINE	= 0x04,
	TTF_STYLE_STRIKETHROUGH	= 0x08 */
int SDLFont::Create(std::string filename, int ptsize, SDL_Color &fontcolor, int style)
{
	int retval = -1;
	
	if(filename != "")
	{
		font_name = filename;

		if(initialized)
		{
			TTF_CloseFont(font);
		}

		font = TTF_OpenFont(filename.c_str(), ptsize);

		if(font != NULL)
		{
			font_size = ptsize;
			font_color = fontcolor;
			font_style = style;

			TTF_SetFontStyle(font, style);

			retval = 0;
			initialized = true;
		}
	}

	return retval;
}
int SDLFont::SetFontSize(int ptsize)
{
	int ret = -1;

	if(initialized)
	{
		TTF_CloseFont(font);
		font = NULL;
		if(Create(font_name, ptsize, font_color, font_style) != 0)
			ret = 0;
	}

	return ret;
}

int SDLFont::SetFontFace(std::string filename)
{
	int ret = -1;

	if(initialized)
	{
		TTF_CloseFont(font);
		font = NULL;
		if(Create(filename, font_size, font_color, font_style) != 0)
			ret = 0;
	}

	return ret;
}

int SDLFont::SetFontColor(SDL_Color color)
{
	int ret = -1;

	if(initialized)
	{
		TTF_CloseFont(font);
		font = NULL;
		if(Create(font_name, font_size, color, font_style) != 0)
			ret = 0;
	}

	return ret;
}

bool SDLFont::Initialized()
{
	return initialized;
}

int SDLFont::PrintText(std::string text, int x, int y, SDL_Surface *dest)
{
	int retval = -1;

	if(initialized)
	{
		sf_text = TTF_RenderText_Blended(font, text.c_str(), font_color);

		rc_src.x = 0;
		rc_src.y = 0;
		rc_src.w = sf_text->w;
		rc_src.h = sf_text->h;
		
		rc_dest.x = x;
		rc_dest.y = y;
		rc_dest.w = sf_text->w;
		rc_dest.h = sf_text->h;

		SDL_BlitSurface(sf_text, &rc_src, dest, &rc_dest);
		
		SDL_FreeSurface(sf_text);
		sf_text = NULL;

		retval = 0;
	}

	return retval;
}

int SDLFont::PrintText(std::string text, SDL_Surface *dest, SDL_Rect *dst_rect, int flags)
{
	int retval = -1;
	
	if(initialized == true)
	{
		sf_text = TTF_RenderText_Blended(font, text.c_str(), font_color);
		if(sf_text)
		{
			rc_src.x = 0;
			rc_src.y = 0;
			rc_src.w = sf_text->w;
			rc_src.h = sf_text->h;
			
			memset(&rc_dest, 0, sizeof(SDL_Rect));

			if(dst_rect != NULL)
			{
				/* set horizontal alignment */
				if(flags & PT_LEFT) rc_dest.x = dst_rect->x;
				if(flags & PT_RIGHT) rc_dest.x = (dst_rect->x + dst_rect->w) - sf_text->w;
				if(flags & PT_CENTER) rc_dest.x = (dst_rect->x + (dst_rect->w / 2)) - (sf_text->w / 2);

				/* set vertical alignment */
				if(flags & PT_TOP) rc_dest.y = dst_rect->y;
				if(flags & PT_BOTTOM) rc_dest.y = (dst_rect->y + dst_rect->h) - sf_text->h;
				if(flags & PT_VCENTER) rc_dest.y = (dst_rect->y + (dst_rect->h / 2)) - (sf_text->h / 2);
			}
			else
			{
				/* set horizontal alignment */
				if(flags & PT_LEFT) rc_dest.x = 0;
				if(flags & PT_RIGHT) rc_dest.x = dest->w - sf_text->w;
				if(flags & PT_CENTER) rc_dest.x = (dest->w / 2) - (sf_text->w / 2);

				/* set vertical alignment */
				if(flags & PT_TOP) rc_dest.y = 0;
				if(flags & PT_BOTTOM) rc_dest.y = dest->h - sf_text->h;
				if(flags & PT_VCENTER) rc_dest.y = (dest->h / 2) - (sf_text->h / 2);
			}

			SDL_BlitSurface(sf_text, &rc_src, dest, &rc_dest);
			
			SDL_FreeSurface(sf_text);
			sf_text = NULL;

			retval = 0;
		}
	}

	return retval;
}