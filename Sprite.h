/** The ifndef directive is a means of ensuring that this file is included 
	only once. This is too avoid redefinition errors. 
*/
#ifndef SPRITE_H
#define SPRITE_H

#include "Definitions.h"
#include "Vector2D.h"

#include <string>
#include <map>
#include <vector>

using std::string;
using std::map;
using std::vector;

struct SDL_Pixel
{
	Uint8 red;
	Uint8 green;
	Uint8 blue;
	Uint8 alpha;
};

class Sprite {
	
public:
	// true if this sprite was the first instance of the file to be loaded
	// cleanup should not be done if this is not the first instance of the file.
	bool primary;
	vector<Sprite*> instances; // contains all instances if this sprite is the primary
	Sprite *parent; // the parent of this sprite if it is an instance

	void AddInstance(Sprite *s);
	void RemoveInstance(Sprite *s);

private:

	Uint16 tilesX, tilesY, tileWidth, tileHeight;
	Vector2D centerPosition; // center of image on screen
	Vector2D origin; // origin is the center of the tile currently being drawn
					 // which is half the tile's width and height
	int xpos, ypos; // top left right
	
	// # of tiles horizontally in the image file	
	void setTileX( int columns) { tilesX = columns; }

	// # of tiles vertically in the image file	
	void setTileY( int rows ) { tilesY = rows; }

protected:
	char filename[300];
/** Initializing a sprite requires that you pass in:
	
	sprite - a pointer to the sprite variable created
	filename - the filename of the spritesheet to be used
	xpos, ypos - initial x and y centerPositions of the sprite
	width, height - width and height of one frame in the spritesheet

	return value: 0 success, -1 failure
	*/
public:
	SDL_Surface *image;
	SDL_Surface *alpha_surf;
	SDL_Rect rect;
	
	int visible;
	int alpha;
	
	Sprite();
	Sprite(const char* filename, int xpos, int ypos, int width = -1, int height = -1, int rows = 1, int columns = 1, int alpha = -1);
	virtual ~Sprite();

	int Init( const char* filename, int xpos, int ypos, int width = -1, int height = -1, int rows = 1, int columns = 1, int alpha = -1);

	/**	This function allows you to load a spritesheet into an sdl_surface. 
		return value: 0 success, -1 failure
		*/
	int Load( const char* filename );

	/** This function draws the sprite onto a destination surface */
	void Draw( SDL_Surface *dest_surf);
	
	/** use this special function to blit a png with an alpha channel with full transparency **/
	int DrawAlphaPNG(SDL_Surface *dest, Uint8 alpha, Uint32 tolerance);

	/** This function will allow a sprite to be animated based on frame numbers.
		The frame numbers are calculated based on the width and height of a 
		frame.
	
		  0   1   2   3   4   5   6   7
		---------------------------------
		|	|	|	|	|	|	|	|	|
		|	|	|	|	|	|	|	|	|
		|	|	|	|	|	|	|	|	|
		---------------------------------

		*/
	void Animate ( Uint16 start_frame, Uint16 end_frame, int num_frames = 1, bool loop = false );
	void Animate_Back ( Uint16 start_frame, Uint16 end_frame, int num_frames = 1 );

	/** This function will be used to displace a sprite.
		Provide the change in xcenterPosition and the change in ycenterPosition.
		*/
	void Move ( int deltaX, int deltaY);

	/** This function is used by the animate function. It sets the current
		frame that is too be displayed. It is only concerned about the
		horizontal direction.
		*/
	void setCurrentFrame( Uint16 frame );

	/** This function is used by the animate function. It sets the current
		row that it is choosing frames from. It is only concerned about the
		vertical direction.
		*/
	void setRow( Uint16 row );

	/** This function is used by the animate function. It returns the current
		row that it is choosing frames from. 
		*/
	Uint16 getRow() const;

	/** This function is used by the animate function. It returns the current
		frame that is to be displayed. 
		*/
	Uint16 getCurrentFrame() const;

	// check if the bounding of this sprite collides with the other sprite's bounding box
	int isCollidingBB( Sprite*);

	// check for pixel collision between this sprite and another one
	bool CheckCollision(Sprite* s);

	// # of tiles horizontally in the image file	
	Uint16 getTileX() const	
	{ 
		return tilesX; 
	} 
	// # of tiles vertically in the image file	
	Uint16 getTileY() const
	{ 
		return tilesY; 
	} 
	
	Uint16 getTileWidth() const
	{
		return rect.w; 
	}
	
	Uint16 getTileHeight() const
	{ 
		return rect.h; 
	}

	void setTileWidth(int w) 
	{
		tileWidth = w; 
	}
	void setTileHeight(int h)
	{ 
		tileHeight = h; 
	}

	SDL_Rect GetBounds() const;
    SDL_Rect GetFrameBounds() const;
	SDL_Rect NormalizeBounds(const SDL_Rect& rect);

	SDL_Rect Sprite::Intersection(const SDL_Rect& boundsA, const SDL_Rect& boundsB);
	
    bool GetAlphaXY(Sprite* entity, int x, int y);
	void setPosition( int x, int y);
	int getX() const { return xpos; }
	int getY() const { return ypos; }
	/*void setCenterPosition( float x, float y)
	{
		centerPosition.setX(x);
		centerPosition.setY(y);
	}*/
	Vector2D getCenterPosition()
	{		
		return centerPosition;
	}

	char *getFilename()
	{
		return filename;
	}
};




#endif //SPRITE_H
