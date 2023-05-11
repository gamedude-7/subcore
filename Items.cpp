#include "Items.h"
HealthPack::HealthPack()
{
	position = Vector2D(0, 0);
}

HealthPack::~HealthPack()
{

}

HealthPack::HealthPack(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_ART_HpPack.PNG", 0, 0, 50, 50, 1, 6) != 0)
	{
		fprintf(stderr, "Unable load Healthpack Spritesheet: %s\n", SDL_GetError());
	}
}

void HealthPack::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);
}

void HealthPack::Update(int frame_increment)
{
	Sprite::Animate(0, 5, frame_increment, true);
}

/////////////

Ore::Ore()
{
	position = Vector2D(0, 0);
}

Ore::~Ore()
{

}

Ore::Ore(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_ART_OreDeposit.PNG", 0, 0) != 0)
	{
		fprintf(stderr, "Unable load Ore Spritesheet: %s\n", SDL_GetError());
	}
}

void Ore::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}


/////////////

ElectricSurges::ElectricSurges()
{
	position = Vector2D(0, 0);
	surgeEndTime = 0;
	surgeStartTime = 0;
}

ElectricSurges::~ElectricSurges()
{
	surgeEndTime = 0;
	surgeStartTime = 0;
}

ElectricSurges::ElectricSurges(double x, double y)
{	
	position = Vector2D(x, y);
	//srand( (unsigned int)time(NULL) );

	random = rand() % 5 + 1;
	if (Sprite::Init("Images/surge.png", 0, 0, 120, 120, 1, 9) != 0)
	{
		fprintf(stderr, "Unable load electric surge Spritesheet: %s\n", SDL_GetError());
	}
}

void ElectricSurges::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{

	setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	
	
	Sprite::Draw(screen);	
	
}

void ElectricSurges::Update(int frame_increment, bool &playSound)
{
	Animate(0, 9, frame_increment, false);
	surgeEndTime = clock();
	if ( (surgeEndTime - surgeStartTime) > (random * CLOCKS_PER_SEC) )
	{
		surgeStartTime = clock();				
		random = rand() % 5 + 1;
		setCurrentFrame(0);
		playSound = true;
	}
	else
	{
		playSound = false;
	}		
}

/////////////

Crystal::Crystal()
{
	position = Vector2D(0, 0);
}

Crystal::~Crystal()
{

}

Crystal::Crystal(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_ART_CrystleDeposit.PNG", 0, 0) != 0)
	{
		fprintf(stderr, "Unable load crystal Spritesheet: %s\n", SDL_GetError());
	}
}

void Crystal::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}


/////////////

CampaignSign::CampaignSign()
{
	position = Vector2D(0, 0);
}

CampaignSign::~CampaignSign()
{

}

CampaignSign::CampaignSign(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_LEVEL_DeepsVille_FNL_Sprits/SC_ART_sign.png", 0, 0) != 0)
	{
		fprintf(stderr, "Unable load campaignSign Spritesheet: %s\n", SDL_GetError());
	}
}

void CampaignSign::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}


/////////////

Generator::Generator()
{
	position = Vector2D(0, 0);
}

Generator::~Generator()
{

}

Generator::Generator(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_LEVEL_DeepsVille_FNL_Sprits/SC_ART_Deepsville_powernode.png", 0, 0) != 0)
	{
		fprintf(stderr, "Unable load Generator Spritesheet: %s\n", SDL_GetError());
	}
}

void Generator::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}


/////////////

Civilian::Civilian()
{
	position = Vector2D(0, 0);
}

Civilian::~Civilian()
{

}

Civilian::Civilian(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/SC_ART_Civilian.PNG", 0, 0, 50, 63, 1, 16) != 0)
	{
		fprintf(stderr, "Unable load Civilian Spritesheet: %s\n", SDL_GetError());
	}
}

void Civilian::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}

void Civilian::Update(int frame_increment)
{
	Sprite::Animate(0, 15, frame_increment, true);	
}


/////////////

LaserDrill::LaserDrill()
{
	position = Vector2D(0, 0);
}

LaserDrill::~LaserDrill()
{

}

LaserDrill::LaserDrill(double x, double y)
{	
	position = Vector2D(x, y);

	if (Sprite::Init("Images/laserdrill.png", 0, 0) != 0)
	{
		fprintf(stderr, "Unable load LaserDrill Spritesheet: %s\n", SDL_GetError());
	}
}

void LaserDrill::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Sprite::setPosition((int)position.x + offset_x - (Sprite::getTileWidth() / 2), (int)position.y + offset_y - (Sprite::getTileHeight() / 2));
	Sprite::Draw(screen);

}