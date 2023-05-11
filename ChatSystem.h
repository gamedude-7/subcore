#ifndef CHAT_SYSTEM_H
#define CHAT_SYSTEM_H
#include <sstream>
#include <string>
#include "menu.h"
#include "subcoremap.h"

class ChatSystem : SDLMenu
{
public:
	ChatSystem( SubCoreMap *scMap );
	~ChatSystem() {	}

	int Run(SDL_Surface *screen, bool use_underlay, bool allow_escape, bool play_music);
	
private:
	//Sprite* mission1ChatPanels[8];
	//string mission1ChatPanels[8];
	std::stringstream value[15];
	int currentChatPanel;
	SubCoreMap* pMap;
	int numOfPanels;
};

#endif