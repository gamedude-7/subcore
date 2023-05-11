#include "Sprite.h"

using namespace std;
#define Maximum(a, b) ((a > b) ? a : b)
#define Minimum(a, b) ((a < b) ? a : b)

// pointers to loaded sprites and their associated alpha surfaces
static map<string, Sprite*> sprites;

Sprite::Sprite()
{
	image = NULL;
	alpha_surf = NULL;
	primary = false;
	parent = NULL;
}

Sprite::Sprite( const char* filename, int xpos, int ypos, int width, int height, int rows, int columns, int alpha)
{
	image = NULL;
	alpha_surf = NULL;
	primary = false;
	parent = NULL;

	if ( Init(filename, xpos, ypos, width, height, rows, columns, alpha) )
	{
		fprintf(stderr, "Unable to load the sprite file %s: %s\n", filename, SDL_GetError());
	}
}

Sprite::~Sprite()
{
	if(primary == true)
	{
		// the primary instance owns all data, and has to free it.
		if(image != NULL)		SDL_FreeSurface(image);
		if(alpha_surf != NULL)	SDL_FreeSurface(alpha_surf);

		// clear all dangling pointers in all instances of this sprite
		for(Uint16 i = 0; i < instances.size(); i++)
		{
			instances[i]->image = NULL;
			instances[i]->alpha_surf = NULL;
			instances[i]->parent = NULL;
		}

		// erase this sprite from the map of loaded sprites
		map<string, Sprite*>::iterator it = sprites.find(filename);
		if(it != sprites.end())
			sprites.erase(it);
	}
	else
	{
		// remove reference to self from parent's instance list
		if(parent != NULL)
			parent->RemoveInstance(this);

		// don't free any pointers because this instance does not own the data
	}
}

void Sprite::AddInstance(Sprite *s)
{
	instances.push_back(s);
}

void Sprite::RemoveInstance(Sprite *s)
{
	for(Uint16 i = 0; i < instances.size(); i++)
	{
		if(instances[i] == s)
		{
			instances.erase(instances.begin() + i);
			break;
		}
	}
}

int Sprite::Init( const char* filename, int xpos, int ypos, int width, int height, int rows, int columns, int alpha) 
{
	map<string, Sprite*>::iterator it = sprites.find(filename);

	// if an instance is being created, copy all data and mark this instance appropriately
	if(it != sprites.end()) // this sprite has already been loaded
	{
		// mark this as an instance, and add it to its parent
		parent = it->second;
		parent->AddInstance(this);
		primary = false;

		memcpy(this->filename, parent->filename, 200);
		this->tilesX			= parent->tilesX;
		this->tilesY			= parent->tilesY;
		this->tileWidth			= parent->tileWidth;
		this->tileHeight		= parent->tileHeight;
		this->centerPosition	= parent->centerPosition;
		this->origin			= parent->origin;
		this->xpos				= parent->xpos;
		this->ypos				= parent->ypos;
		this->image				= parent->image;
		this->alpha_surf		= parent->alpha_surf;
		this->rect				= parent->rect;
		this->visible			= TRUE;
		this->alpha				= parent->alpha;

		return 0; //an instance was created.
	}
	else
	{
		// this sprite hasn't been loaded yet, so load it.
		if( Load( filename ) == 0 )
		{
			// mark this as the primary instance and add it to the map
			primary = true;
			sprites[filename] = this;


			this->alpha = alpha;

			rect.x = 0;
			rect.y = 0;

			if(width == -1)
			{
				rect.w = image->w;
				setTileWidth(image->w);
			}
			else
			{
				rect.w = width;
				setTileWidth(width);
			}

			if(height == -1)
			{
				rect.h = image->h;
				setTileHeight(image->h);
			}
			else
			{
				rect.h = height;
				setTileHeight(height);
			}

			// create a colorkey surface the size of one frame to use for alpha blending
			alpha_surf = SDL_CreateRGBSurface(SDL_SWSURFACE | SDL_SRCCOLORKEY, rect.w, rect.h, 32, 0, 0, 0, 0);
		
			// set the color key for this new surface to magenta
			SDL_SetColorKey(alpha_surf, SDL_SRCCOLORKEY, SDL_MapRGB(alpha_surf->format, 255, 0, 255));

			setTileX(columns); 
			setTileY(rows);

			this->xpos = xpos;
			this->ypos = ypos;

			origin.setX( getTileWidth() / 2.0f);
			origin.setY( getTileHeight() / 2.0f);

			centerPosition.setX((float)(xpos + rect.w / 2));
			centerPosition.setY((float)(ypos + rect.h / 2));

			int len = strlen(filename);
			strncpy(this->filename,filename,len);
			this->filename[len] = '\0';

			visible = TRUE;

			return 0; //success
		}
	}

	return 1; //fail
}

int Sprite::Load( const char* filename ) 
{
	SDL_Surface* temp = IMG_Load(filename);
	if( temp != NULL )
	{
		image = SDL_DisplayFormatAlpha(temp);
		SDL_SetAlpha(image, SDL_SRCALPHA, SDL_ALPHA_TRANSPARENT);

		SDL_FreeSurface(temp);

		return 0;
	}

	fprintf( stderr, "Could not load image: %s", SDL_GetError());

	return 1; // fail
}

int Sprite::DrawAlphaPNG(SDL_Surface *dest, Uint8 alpha, Uint32 tolerance)
{
	if(image == NULL || alpha_surf == NULL) return 0;

	// fill the alpha surface with magenta
	SDL_FillRect(alpha_surf, NULL, SDL_MapRGB(alpha_surf->format, 255, 0, 255));

	// set the alpha level for the alpha surface
	SDL_SetAlpha(alpha_surf, SDL_SRCALPHA, alpha);

	// lock the main sprite surface before working on it
	SDL_LockSurface(image);
	SDL_LockSurface(alpha_surf);

	// get a useful pointer
	SDL_Pixel *pImage = (SDL_Pixel*)image->pixels;
	SDL_Pixel *pAlpha = (SDL_Pixel*)alpha_surf->pixels;
	
	// store the location of the pixels being worked on
	Uint32 pxl;
	Uint32 row = rect.y * image->w;

	// copy over all the colored pixels from the png to the new image
	for(int y = rect.y; y < (rect.y + rect.h); y++)
	{
		for(int x = rect.x; x < (rect.x + rect.w); x++)
		{
			pxl = row + x;

			// copy over all of the pixels from the PNG image
			if(pImage[pxl].alpha > tolerance)
			{
				memcpy(pAlpha, &pImage[pxl], 24);
			}
			pAlpha++;
		}
		row += image->w;
	}

	// unlock the sprite's surface when done
	SDL_UnlockSurface(image);
	SDL_UnlockSurface(alpha_surf);

	//create the destination rectangle
	SDL_Rect dst_rect;
	dst_rect.x = xpos;
	dst_rect.y = ypos;
	//dst_rect.w = alpha_surf->clip_rect.w;
	//dst_rect.h = alpha_surf->clip_rect.h;

	// finally blit the surface to the destination
	SDL_BlitSurface(alpha_surf, &alpha_surf->clip_rect, dest, &dst_rect);

	return 0;
}

void Sprite::Draw( SDL_Surface *dest_surf)
{
	if(image != NULL && visible == TRUE)
	{
		SDL_Rect dest = { xpos, ypos, 0, 0};
		SDL_BlitSurface(image, &rect, dest_surf, &dest);
	}
}

void Sprite::Animate ( Uint16 start_frame, Uint16 end_frame, int num_frames, bool loop )
{
	Uint16 current_frame = getCurrentFrame();

	for(int i = 0; i < num_frames; i++)
	{
		if (loop)
		{
			++current_frame;
			if(current_frame < start_frame || current_frame > end_frame )
				current_frame = start_frame;
			else{
				if(current_frame > end_frame)
					current_frame = start_frame;
			}
		}
		else
		{
			if (current_frame <end_frame)
				++current_frame;
		}
	}

	setCurrentFrame( current_frame);
}

void Sprite::Animate_Back ( Uint16 start_frame, Uint16 end_frame, int num_frames )
{
	// BROKEN!! fix before using
	Uint16 current_frame = getCurrentFrame();
	
	for(int i = 0; i < num_frames; i++)
	{
		if (current_frame > start_frame)
			--current_frame;
	}

	setCurrentFrame(current_frame);
}

void Sprite::Move ( int deltaX, int deltaY)
{
	if(image != NULL)
	{
		xpos += deltaX;
		ypos += deltaY;
		centerPosition.setX((float)(xpos+this->image->w/2));
		centerPosition.setY((float)(ypos+this->image->h/2));
	}
}

void Sprite::setCurrentFrame( Uint16 frame )
{
	if(!rect.w)
		return;
	
	rect.x  = rect.w * frame;
}
void Sprite::setRow( Uint16 row )

{
	if(!rect.h)
		return;
	
	rect.y  = rect.h * row;
}

Uint16 Sprite::getRow() const
{
	if(!rect.h)
		return 0;
	return
		rect.y/ rect.h;
}

Uint16 Sprite::getCurrentFrame( ) const
{
	if(!rect.w)
		return 0;
	return
		rect.x/ rect.w;
}

int Sprite::isCollidingBB( Sprite* s2)
{
/** bottom of sprite 1 is above top of sprite 2 */
	if( (ypos + rect.h) < s2->ypos )
		return FALSE;

	/** top of sprite 1 is below bottom of sprite 2 */
	if( ypos > (s2->ypos + s2->rect.h) )
		return FALSE;

	/** right of sprite 1 is less than left of sprite 2 */
	if( (xpos + rect.w) < s2->xpos )
		return FALSE;

	/** left of sprite 1 is greater than right of sprite 2 */
	if( xpos > (s2->xpos + s2->rect.w) )
		return FALSE;

	return TRUE;
}
bool Sprite::CheckCollision(Sprite* sprite)
{
	if(this->image != NULL)
	{
		// dont collide with invisible sprites
		if(sprite->visible == false || this->visible == false)
			return false;

		SDL_Rect collisionRect = Intersection(this->GetBounds(), sprite->GetBounds());
	
		if(collisionRect.w == 0 && collisionRect.h == 0)
			return false;

		SDL_Rect normalA = this->NormalizeBounds(collisionRect);
		SDL_Rect normalB = sprite->NormalizeBounds(collisionRect);

		for(int y = 0; y < collisionRect.h; y++)	
			for(int x = 0; x < collisionRect.w; x++)
				if(GetAlphaXY(this, normalA.x + x, normalA.y + y) && GetAlphaXY(sprite, normalB.x + x, normalB.y + y))
					return true;
	}

    return false;
}

SDL_Rect Sprite::Intersection(const SDL_Rect& boundsA, const SDL_Rect& boundsB)
{
    int x1 = Maximum(boundsA.x, boundsB.x);
    int y1 = Maximum(boundsA.y, boundsB.y);
    int x2 = Minimum(boundsA.x + boundsA.w, boundsB.x + boundsB.w);
    int y2 = Minimum(boundsA.y + boundsA.h, boundsB.y + boundsB.h);
   
    int width = x2 - x1;
    int height = y2 - y1;
   
    if(width > 0 && height > 0)
    {
        SDL_Rect intersect = {x1, y1, width, height};
        return intersect;
    }
    else
    {
        SDL_Rect intersect = {0, 0, 0, 0};
        return intersect;
    }
}

SDL_Rect Sprite::GetBounds() const
{
    SDL_Rect bounds;
    bounds.x = (Sint16)(centerPosition.getX() - origin.getX());
    bounds.y = (Sint16)(centerPosition.getY() - origin.getY());
    bounds.w = (Sint16)(getTileWidth());
    bounds.h = (Sint16)(getTileHeight());

    return bounds;
}

// rect of the current frame image
SDL_Rect Sprite::GetFrameBounds() const
{
	
    SDL_Rect frameBounds;
    frameBounds.x = (Sint16)(getCurrentFrame() % tilesX * getTileWidth());
    frameBounds.y = (Sint16)(getRow() * getTileHeight());
    frameBounds.w = (Sint16)(getTileWidth());
    frameBounds.h = (Sint16)(getTileHeight());
   
    return frameBounds;
}

// returns rect in the sprite image
SDL_Rect Sprite::NormalizeBounds(const SDL_Rect& rect)
{
	SDL_Rect normalized;
    normalized.x = rect.x - (Sint16)centerPosition.getX() + (Sint16)origin.getX() + GetFrameBounds().x;
    normalized.y = rect.y - (Sint16)centerPosition.getY() + (Sint16)origin.getY() + GetFrameBounds().y;
    normalized.w = rect.w;
    normalized.h = rect.h;
   
    return normalized;
}

bool Sprite::GetAlphaXY(Sprite* entity, int x, int y)
{
	Uint8 red, green, blue;
	Uint8 alpha = 0;

	if(this->image != NULL && entity->image!=NULL)
	{
		if (y < 0)
		{
			return false;
		}

		int bpp = entity->image->format->BytesPerPixel;
		Uint8* p = (Uint8*)entity->image->pixels + y * entity->image->pitch + x * bpp;
		Uint32 pixelColor = 0;
   
		switch(bpp)
		{
			case(1):
				pixelColor = *p;
				break;
			case(2):
				pixelColor = *(Uint16*)p;
				break;
			case(3):
				if(SDL_BYTEORDER == SDL_BIG_ENDIAN)
					pixelColor = p[0] << 16 | p[1] << 8 | p[2];
				else
					pixelColor = p[0] | p[1] << 8 | p[2] << 16;
				break;
			case(4):
				  pixelColor = *(Uint32*)p;
				break;
		}
   
		
		SDL_GetRGBA(pixelColor, entity->image->format, &red, &green, &blue, &alpha);
	}

    return alpha > 250;
}


//crashed when i fight the final boss
//bool Sprite::GetAlphaXY(Sprite* entity, int x, int y)
//{
//	bool ret = false;
//	if(image != NULL)
//	{
//		// PNGs with alpha channels are 32 bits(4 bytes) per pixel
//		Uint32 *pixel = ((Uint32*)entity->image->pixels) + (x + y * entity->image->w);
//		ret = ((Uint8)((*pixel & entity->image->format->Amask) >> entity->image->format->Ashift) > 200);
//	}
//
//	return ret;
//}


void Sprite::setPosition(int x, int y)
{
	xpos = x;
	ypos = y;
	centerPosition.setX(xpos + rect.w / 2);
	centerPosition.setY(ypos + rect.h / 2);
}

