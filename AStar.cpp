#include "AStar.h"

AStar::AStar( UndirectedGraph graph )
{	
	aGraph = graph;
}

AStar::~AStar()
{
	// destroy graph
	
}

int AStar::GetClosestNodeToPosition( Vector2D pos ) 
{			 	
	return aGraph.GetClosestNodeToPosition(pos);
}


bool AStar::foundOnClosedList( Node n )
{
	Node c;
	for (list< Node >::iterator it = closedList.begin(); it != closedList.end(); it++)
	{
		c = (Node)*it;
		if (n.m_vPosition == c.m_vPosition)
		{
			return true;
		}
	}
	return false;
}


void AStar::removeNodeFromOpenList( Node n )
{	
	Node o;
	list< Node >::iterator nextIt;
	for (list< Node >::iterator it = openList.begin(); it != openList.end(); )
	{
		o = (Node)*it;
		if (n.m_vPosition == o.m_vPosition)
		{			
			nextIt = it;
			nextIt++;
			openList.erase(it);		
			it = nextIt;
		}
		else
		{
			it++;
		}
	}	
}


bool AStar::CreatePathToPosition( Vector2D StartPos, Vector2D TargetPos, std::vector<Vector2D>& path)
{			 					
	int idx = 0;
	int startNodeIndex = GetClosestNodeToPosition(StartPos);
	int currentNodeIndex = startNodeIndex;		

	openList.clear(); // clear the openlist so it be ready for next time this function gets called

	// clear out all the parents so it be ready for next time this function gets called
	for (int i=0; i < aGraph.m_maxVerts; i++)
	{						
		aGraph.m_vertices[i].parent = NULL;						
	}

	A = aGraph.m_vertices[startNodeIndex]; // point A
	m_vDestinationPos = TargetPos;
	B = aGraph.m_vertices[GetClosestNodeToPosition( m_vDestinationPos )]; // point B
	double lowestCost = (double)INT_MAX;
	int adjacentNodeID = -1;
	Node *currentNode = &A;
	Node *adjacentNode;
	list< Node >::iterator nodeIt;

	// Begin at the A Node and add it to an “open list” of
	// squares to be considered.	
	openList.push_back(A);	

	nodeIt = openList.begin();
	
	closedList.clear();
	do
	{		
		if (A.m_vPosition==B.m_vPosition)
		{		
			break;
		}
		/*Look at all the reachable or walkable squares adjacent to the
		current Node*/						
		openList.clear();
		for (int i = 0; i < (int)aGraph.m_adjList[currentNode->ID].size(); i++) 
		{
			int adjIdx = aGraph.m_adjList[currentNode->ID][i];
			adjacentNode = &aGraph.m_vertices[adjIdx];	
			// For each of these squares, save current node as the parent									
			if ( !foundOnClosedList(*adjacentNode) )
			{			
				adjacentNode->parent = currentNode;		
				openList.push_back( *adjacentNode );
			}			
		}

		//Drop it from the open list and add it to the closed list.					
		removeNodeFromOpenList(*currentNode);
		if (!foundOnClosedList(*currentNode))
			closedList.push_back(*currentNode);		

		/*Next, we choose one of the adjacent
		squares on the open list and more or less
		repeat the earlier process
		-But which square do we choose?
		–The one with the lowest F(n) cost.
		–F(n) = G(n) + H(n)
		*/
		Node n;

		Node parentNode;
		Vector2D vec;
		lowestCost = (double)INT_MAX;	
	
		//choose the lowest F
		//score node from all those that are on the open list			
		for (list< Node >::iterator it = openList.begin(); it != openList.end(); it++, idx++)
		{			
			
			n = (Node)*it;						
			// if found On Closed List 			
			if ( foundOnClosedList( n ) )
			{
				// skip this node
				continue;
			}
			if ( F( n ) < lowestCost )		
			{			
				lowestCost = F( n );
				currentNode = &aGraph.m_vertices[n.ID];				
				nodeIt = it;
			}	
		}		

		if (openList.empty())
		{
			currentNode = currentNode->parent;
		}
	
	} while ( currentNode->ID != B.ID); // while current node isn't end node
	list<Vector2D> pathList;
	while ( currentNode->parent != NULL)
	{		
		
		pathList.push_front( currentNode->m_vPosition );
		currentNode = currentNode->parent;
	}	
	for (list< Vector2D >::iterator it = pathList.begin(); it!=pathList.end();it++)
	{
		Vector2D v = (Vector2D)*it;	
		path.push_back(v);
	}		
		
	return true;
}


double AStar::F( Node n )
{
	return ( G(n) + H(n) );
}
// distance from the beginning to this node

double AStar::G( Node n )
{	
	//Node<T> node = n;
	double cost = 0.0;
	
	//if(aGraph.m_adjList[n.ID][0].parent!=NULL  )	
	if (n.parent != NULL )
	{	
		cost = G(*n.parent) + aGraph.calculateCost(*n.parent,n);		
	}	
	return cost;
}
//
//H(n) = the estimated movement cost to move from
//that given node to the final destination,
//point B. ( Manhattan distance )

double AStar::H( Node n )
{
	double cost = 0.0;
	cost = aGraph.calculateCost(B,n);
	return cost;
}


