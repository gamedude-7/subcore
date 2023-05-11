/*******************************************************************************

Coded By: Nicolas Jinchereau
Last Updated: Dec 1st 2010

SubCoreMap: This class loads map data from a file, and stores gameplay data
about enemy states and attributes. LoadFromFile() can be called to load the data
from a *.scmp(SubCore Map) file that was exported using the SubCore map editing
script for 3D Studio Max. When LoadFromFile() is called, a copy of all the map
data is made, and stored in the variables labelled "MODIFIABLE COPY OF MAP DATA"
that data can be modified or deleted at any time. Call ResetMap() to load a fresh
copy of the map data into those variables.

*******************************************************************************/

#ifndef INC_SUBCOREMAP_H
#define INC_SUBCOREMAP_H

#include "Definitions.h"
#include <fstream>
#include <vector>
#include <string>
#include "Vector2D.h"
#include "Enemy.h"
#include "Sprite.h"
#include "Items.h"
#include "current.h"
#include "AStar.h"
#include "collider.h"

struct MAPREGION
{
	Vector2D center;
	double radius;
	bool valid;
};

//often you will want a navgraph node to contain additional information.
//(for example a node might represent the position of an item type
//such as health, thereby enabling a search algorithm to search a graph
//for that item type)
//class ExtraInfo // for the graph
//{
//};

class Collider;

class SubCoreMap
{
public:
	SubCoreMap();
	~SubCoreMap();

	int getLevel() { return mapID; }

	/* loads an *.emap file */
	bool LoadMapData(char *filename, int level); // returns false on failure
	bool LoadMapBackground(char *filename); // returns false on failure
	bool LoadMapMidground(char *filename); // returns false on failure
	bool LoadMapForeground(char *filename); // returns false on failure
	bool LoadMiniMap(char *filename); // returns false on failure

	Sprite *GetBackground()
	{
		return background;
	}

	Sprite *GetForeground() 
	{
		return foreground;
	}
	Sprite *GetMidground() {return midground;}
	Sprite *GetMiniMap() {return minimap;}


	// clears all the data that was loaded from file
	void ClearFileData();

	/* gets the start position of the sub in the map */
	Vector2D GetStartPos();
	
	int ReadPoint(std::ifstream &from, Vector2D &to_point);
	int ReadPointSet(std::ifstream &from, std::vector<Vector2D> &to_vector);
	int ReadSegmentSet(std::ifstream &from, std::vector<LINESEGMENT> &to_vec);
	int ReadSegmentLoopSet(std::ifstream &from, std::vector<SEGMENTLOOP> &to_loop);
	int ReadRegion(std::ifstream &from, MAPREGION &to_region);
	int ReadRegionSet(std::ifstream &from, std::vector<MAPREGION> &to_vec);
	int ReadString(std::ifstream &from, std::string &to);
	int ReadGraph(std::ifstream &from, std::vector<UndirectedGraph> &graph);

	// copies the file data to temporary modifiable values
	void ResetMap();

	// clears all the modifiable variables and frees memory
	void ClearTemporaries();

	// remove pirate ship from the list	
	int removePirateShipAt(int index);
	int removeEelAt(int index);
	
	//bool LoadDeepsvillePaths();
	/**********************************************************************************/
	/*      MODIFIABLE COPY OF MAP DATA, use these to track map entities in game.     */
	/**********************************************************************************/

	Vector2D						current_pos;
	std::vector<SEGMENTLOOP>		borders;
	std::vector<Fish*>				fishes;
	std::vector<Current*>			currents;
	std::vector<Crystal*>			crystals;
	std::vector<Ore*>				ore;
	std::vector<ElectricSurges*>	electricsurges;
	std::vector<Turret*>			turrets;
	std::vector<RoamingDrone*>		drones;
	std::vector<Mine*>				mines;
	std::vector<AnglerFish*>		anglerfishes;
	std::vector<StingRay*>			stingrays;
	std::vector<ElectricEel*>		eels;
	std::vector<HealthPack*>		healthpacks;
	std::vector<CampaignSign*>		campaignsigns;
	std::vector<Civilian*>			civilians;
	std::vector<LaserDrill*>		laserdrills;		
	std::vector<PirateShip*>		pirateships;
	std::vector<Generator*>			generators;
	std::vector<MAPREGION*>			mapregions;
	//std::vector<UndirectedGraph>	graphs;
	
	friend class Collider;


private:

	Sprite *background;
	Sprite *foreground;
	Sprite *midground;
	Sprite *minimap;

	/**********************************************************************************/
	/*    Do not change these values, use the temporary ones in the public section    */
	/**********************************************************************************/

	/* MAP DATA FROM FILE */
	Vector2D start_pos_p;
	std::vector<SEGMENTLOOP> borders_p;
	std::vector<SEGMENTLOOP> fishes_p;
	std::vector<LINESEGMENT> currents_p;
	std::vector<Vector2D> crystals_p;
	std::vector<Vector2D> ore_p;
	std::vector<Vector2D> electricsurges_p;
	std::vector<Vector2D> turrets_p;
	std::vector<Vector2D> drones_p;
	std::vector<Vector2D> mines_p;
	std::vector<Vector2D> anglerfishes_p;
	std::vector<Vector2D> stingrays_p;
	std::vector<Vector2D> eels_p;
	std::vector<Vector2D> healthpacks_p;
	std::vector<Vector2D> campaignsigns_p;
	std::vector<Vector2D> civilians_p;
	std::vector<Vector2D> laserdrills_p;		
	std::vector<Vector2D> pirateships_p;
	std::vector<Vector2D> generators_p;	
	std::vector<MAPREGION> mapregions_p;
	std::vector<UndirectedGraph> graphs_p;
	int mapID;
};

#endif /* INC_SUBCOREMAP_H */