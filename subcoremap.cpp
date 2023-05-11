#include "subcoremap.h"

using namespace std;

SubCoreMap::SubCoreMap()
{
	current_pos = Vector2D(0, 0);
	start_pos_p = Vector2D(0, 0);
	background = NULL;
	midground = NULL;
	foreground = NULL;
	minimap = NULL;
}

SubCoreMap::~SubCoreMap()
{
	if(background != NULL) delete background;
	if(midground != NULL) delete midground;
	if(foreground != NULL) delete foreground;
	if(minimap != NULL) delete minimap;

	ClearTemporaries();
	ClearFileData();
}

bool SubCoreMap::LoadMapBackground(char *filename)
{
	if(background != NULL) delete background;
	background = new Sprite();

	return (bool)(background->Init(filename, 0, 0) == 0);
}

bool SubCoreMap::LoadMapMidground(char *filename)
{
	if(midground != NULL) delete midground;
	midground = new Sprite();

	return (bool)(midground->Init(filename, 0, 0) == 0);
}

bool SubCoreMap::LoadMapForeground(char *filename)
{
	if(foreground != NULL) delete foreground;
	foreground = new Sprite();

	return (bool)(foreground->Init(filename, 0, 0) == 0);
}

bool SubCoreMap::LoadMiniMap(char *filename)
{
	if(minimap != NULL) delete minimap;
	minimap = new Sprite();

	return (bool)(minimap->Init(filename, 0, 0) == 0);
}


bool SubCoreMap::LoadMapData(char *filename, int level)
{
	bool ret = true;
	mapID = level;
	ifstream fin;

	fin.open(filename, ios_base::in | ios_base::binary);
	std::string temp;
	if(fin.is_open() && fin.good())
	{
		// read filename of the map background image
		ReadString(fin, temp);

		// read in the player's start position as a 2D vector
		ReadPoint(fin, start_pos_p);

		// read in all the line segments that make up the level border
		ReadSegmentLoopSet(fin, borders_p);
		
		// read in all the fishpaths as an vector of vectors of line segments
		ReadSegmentLoopSet(fin, fishes_p);

		// read in all the currents as a vector of line segments
		ReadSegmentSet(fin, currents_p);

		// read in all the currents as a vector of line segments
		ReadPointSet(fin, crystals_p);

		// read in all the currents as a vector of line segments
		ReadPointSet(fin, ore_p);

		//read in all of the positions
		ReadPointSet(fin, electricsurges_p);
		ReadPointSet(fin, turrets_p);
		ReadPointSet(fin, drones_p);
		ReadPointSet(fin, mines_p);
		ReadPointSet(fin, anglerfishes_p);
		ReadPointSet(fin, stingrays_p);
		ReadPointSet(fin, eels_p);
		ReadPointSet(fin, healthpacks_p);
		ReadPointSet(fin, campaignsigns_p);
		ReadPointSet(fin, civilians_p);
		ReadPointSet(fin, laserdrills_p);
		ReadPointSet(fin, pirateships_p);
		ReadPointSet(fin, generators_p);
		ReadRegionSet(fin, mapregions_p);
		ReadGraph(fin, graphs_p);
	}

	/* check if any of the reads failed incase the file is corrupted */
	if(fin.fail() == true)
	{
		ClearFileData();
		ret = false;
	}
	
	
	/* close the map file */
	fin.close();
	
	// make a modifiable copy of all the map data
	ResetMap();

	
	return true;
}

void SubCoreMap::ResetMap()
{
	ClearTemporaries();

	current_pos = start_pos_p;
	borders = borders_p;
	//graphs = graphs_p;

	for(Uint32 i = 0; i < fishes_p.size(); i++)
	{
		Fish *f = new Fish(fishes_p[i], FISHSPEED);
		fishes.push_back(f);
	}
	
	for(Uint32 i = 0; i < crystals_p.size(); i++)
	{
		Crystal *c = new Crystal(crystals_p[i].x, crystals_p[i].y);
		crystals.push_back(c);
	}
	
	for(Uint32 i = 0; i < ore_p.size(); i++)
	{
		Ore *o = new Ore(ore_p[i].x, ore_p[i].y);
		ore.push_back(o);
	}

	for(Uint32 i = 0; i < electricsurges_p.size(); i++)
	{
		ElectricSurges *s = new ElectricSurges(electricsurges_p[i].x, electricsurges_p[i].y);
		electricsurges.push_back(s);
	}	

	for(Uint32 i = 0; i < currents_p.size(); i++)
	{
		Current *c = new Current(currents_p[i].v1, currents_p[i].v2);
		currents.push_back(c);
	}

	for(Uint32 i = 0; i < turrets_p.size(); i++)
	{
		Turret *t = new Turret(turrets_p[i].x, turrets_p[i].y);
		turrets.push_back(t);
	}

	for(Uint32 i = 0; i < drones_p.size(); i++)
	{
		RoamingDrone *d = new RoamingDrone(drones_p[i].x, drones_p[i].y, graphs_p[0], borders);
		drones.push_back(d);
	}

	for(Uint32 i = 0; i < mines_p.size(); i++)
	{
		Mine *m = new Mine( mines_p[i].x, mines_p[i].y);
		mines.push_back(m);
	}

	for(Uint32 i = 0; i < anglerfishes_p.size(); i++)
	{
		AnglerFish *a = new AnglerFish( anglerfishes_p[i].x, anglerfishes_p[i].y, graphs_p[0], borders );
		anglerfishes.push_back(a);
	}

	for(Uint32 i = 0; i < stingrays_p.size(); i++)
	{
		StingRay *s = new StingRay( stingrays_p[i].x, stingrays_p[i].y, graphs_p[0], borders );
		stingrays.push_back(s);
	}

	for(Uint32 i = 0; i < eels_p.size(); i++)
	{
		ElectricEel *e = new ElectricEel( eels_p[i].x, eels_p[i].y, graphs_p[0], borders);
		eels.push_back(e);
	}	

	for(Uint32 i = 0; i < healthpacks_p.size(); i++)
	{
		HealthPack *h = new HealthPack( healthpacks_p[i].x, healthpacks_p[i].y );
		healthpacks.push_back(h);
	}

	for(Uint32 i = 0; i < campaignsigns_p.size(); i++)
	{
		CampaignSign *c = new CampaignSign( campaignsigns_p[i].x, campaignsigns_p[i].y );
		campaignsigns.push_back(c);
	}

	for(Uint32 i = 0; i < generators_p.size(); i++)
	{
		Generator *g = new Generator( generators_p[i].x, generators_p[i].y );
		generators.push_back(g);
	}

	for(Uint32 i = 0; i < civilians_p.size(); i++)
	{
		Civilian *c = new Civilian( civilians_p[i].x, civilians_p[i].y );
		civilians.push_back(c);
	}
	
	for(Uint32 i = 0; i < laserdrills_p.size(); i++)
	{
		LaserDrill *l = new LaserDrill( laserdrills_p[i].x, laserdrills_p[i].y );
		laserdrills.push_back(l);
	}

	for(Uint32 i = 0; i < pirateships_p.size(); i++)
	{
		PirateShip *p = new PirateShip( pirateships_p[i].x, pirateships_p[i].y );
		pirateships.push_back(p);
	}
	
	for(Uint32 i = 0; i < mapregions_p.size(); i++)
	{
		MAPREGION *m = new MAPREGION();
		m->center = mapregions_p[i].center;
		m->radius = mapregions_p[i].radius;
		m->valid = mapregions_p[i].valid;
		mapregions.push_back(m);
	}


}

void SubCoreMap::ClearTemporaries()
{
	current_pos = Vector2D(0, 0);
	borders.clear();

	while(!fishes.empty())
	{
		delete fishes.back();
		fishes.pop_back();
	}
	
	while(!crystals.empty())
	{
		delete crystals.back();
		crystals.pop_back();	
	}

	while(!ore.empty())
	{
		delete ore.back();
		ore.pop_back();
	}

	while(!electricsurges.empty())
	{
		delete electricsurges.back();
		electricsurges.pop_back();
	}

	while(!currents.empty())
	{
		delete currents.back();
		currents.pop_back();
	}

	while(!turrets.empty())
	{
		delete turrets.back();
		turrets.pop_back();
	}
	while(!drones.empty())
	{
		delete drones.back();
		drones.pop_back();
	}

	while(!mines.empty())
	{
		delete mines.back();
		mines.pop_back();
	}

	while(!anglerfishes.empty())
	{
		delete anglerfishes.back();
		anglerfishes.pop_back();
	}
	
	while(!stingrays.empty())
	{
		delete stingrays.back();
		stingrays.pop_back();
	}
	
	while(!eels.empty())
	{
		delete eels.back();
		eels.pop_back();
	}

	while(!healthpacks.empty())
	{
		delete healthpacks.back();
		healthpacks.pop_back();
	}

	while(!campaignsigns.empty())
	{
		delete campaignsigns.back();
		campaignsigns.pop_back();
	}
	
	while(!civilians.empty())
	{
		delete civilians.back();
		civilians.pop_back();
	}
	
	while(!laserdrills.empty())
	{
		delete laserdrills.back();
		laserdrills.pop_back();
	}
	
	while(!pirateships.empty())
	{
		delete pirateships.back();
		pirateships.pop_back();
	}
	
	while(!generators.empty())
	{
		delete generators.back();
		generators.pop_back();
	}
	
	while(!mapregions.empty())
	{
		delete mapregions.back();
		mapregions.pop_back();
	}
}

void SubCoreMap::ClearFileData()
{
	start_pos_p = Vector2D(0, 0);
	borders_p.clear();
	fishes_p.clear();
	currents_p.clear();
	crystals_p.clear();
	ore_p.clear();
	electricsurges_p.clear();
	turrets_p.clear();
	drones_p.clear();
	mines_p.clear();
	anglerfishes_p.clear();
	stingrays_p.clear();
	eels_p.clear();
	healthpacks_p.clear();
	campaignsigns_p.clear();
	civilians_p.clear();
	laserdrills_p.clear();	
	pirateships_p.clear();
	generators_p.clear();
	mapregions_p.clear();
	graphs_p.clear();
}

int SubCoreMap::ReadPoint(std::ifstream &from, Vector2D &to_point)
{
	from >> to_point.x >> to_point.y;
	return 1;
}

int SubCoreMap::ReadRegion(std::ifstream &from, MAPREGION &to_region)
{		
	from >> to_region.center.x >> to_region.center.y >> to_region.radius;	
	return 1;
}

int SubCoreMap::ReadRegionSet(std::ifstream &from, std::vector<MAPREGION> &to_vec)
{
	int num_regions = 0;
	from >> num_regions;
	for(int i = 0; i < num_regions; i++)
	{
		MAPREGION region_in;
		ReadRegion(from, region_in);
		region_in.valid = true;
		to_vec.push_back(region_in);
	}

	return num_regions;
}

int SubCoreMap::ReadPointSet(std::ifstream &from, std::vector<Vector2D> &to_vec)
{
	int num_points = 0;
	from >> num_points;
	for(int i = 0; i < num_points; i++)
	{
		Vector2D point_in;
		from >> point_in.x >> point_in.y;
		to_vec.push_back(point_in);
	}

	return num_points;
}

int SubCoreMap::ReadSegmentSet(std::ifstream &from, std::vector<LINESEGMENT> &to_vec)
{
	int num_segs = 0;
	from >> num_segs;

	for(int i = 0; i < num_segs; i++)
	{
		LINESEGMENT seg_in;
		from >> seg_in.v1.x >> seg_in.v1.y >> seg_in.v2.x >> seg_in.v2.y;
		to_vec.push_back(seg_in);
	}

	return num_segs;
}

int SubCoreMap::ReadSegmentLoopSet(std::ifstream &from, std::vector<SEGMENTLOOP> &to_loop)
{
	int num_loops = 0;
	from >> num_loops;
	for(int i = 0; i < num_loops; i++)
	{
		SEGMENTLOOP fishpath_in;
			
		ReadSegmentSet(from, fishpath_in);
		
		to_loop.push_back(fishpath_in);
	}
	return num_loops;
}

int SubCoreMap::ReadString(std::ifstream &from, std::string &to)
{
	getline(from, to);
	return 0;
}

Vector2D SubCoreMap::GetStartPos()
{
	return start_pos_p;
}

int SubCoreMap::ReadGraph(std::ifstream &from, std::vector< UndirectedGraph > &graphs)
{
	Vector2D waypoint_in;
	Uint16 adj_i;
	int num_graphs;
	int num_waypoints;
	int num_adjacent_verts;

	// read number of graphs
	from >> num_graphs;
	
	for(int g = 0; g < num_graphs; g++)
	{
		UndirectedGraph graph_in;

		// read number of waypoints in this graph
		from >> num_waypoints;
				
		for(int w = 0; w < num_waypoints; w++)
		{
			// read the coordinates of this waypoint
			from >> waypoint_in.x >> waypoint_in.y;

			// add the waypoint to the graph
			graph_in.addNode( Vector2D(waypoint_in.x, waypoint_in.y) );
		}

		for(int w = 0; w < num_waypoints; w++)
		{
			// read in number of adjacent vertices
			from >> num_adjacent_verts;

			for(int a = 0; a < num_adjacent_verts; a++)
			{
				// read in the index of this adjacent vertex
				from >> adj_i;
				graph_in.addEdge(w, adj_i);				
			}
		}

		graphs.push_back(graph_in);
	}
	return 0;
}

int SubCoreMap::removePirateShipAt(int index)
{
	delete pirateships[index];
	pirateships[index] = NULL;
	pirateships.erase(pirateships.begin() + index);
	return 0;
}

int SubCoreMap::removeEelAt(int index)
{
	delete eels[index];
	eels[index] = NULL;
	eels.erase(eels.begin() + index);
	return 0;
}