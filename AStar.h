#ifndef ASTAR_H
#define ASTAR_H

#include "Definitions.h"
#include "UndirectedGraph.h"

using namespace std;

class AStar
{
public:
	AStar() {};	
	AStar(UndirectedGraph graph);
	~AStar();
	
	std::list< Node > openList;
	std::list< Node > closedList;
	int GetClosestNodeToPosition( Vector2D pos ) ;
	bool CreatePathToPosition( Vector2D StartPos, Vector2D TargetPos, std::vector<Vector2D>& path );
	bool foundOnClosedList( Node n );
	void removeNodeFromOpenList( Node n );
	double F( Node n );
	double G( Node n );
	double H( Node n );
	UndirectedGraph getGraph() { return aGraph; }
private:	
	
	UndirectedGraph aGraph;
	//this is the position the bot wishes to plan a path to reach
	Vector2D m_vDestinationPos;
	Node A;
	Node B;

};


#endif