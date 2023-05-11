#ifndef GRAPH_H
#define GRAPH_H
#include <sstream>
#include <vector>
#include "Vector2D.h"

using namespace std;
//often you will want a navgraph node to contain additional information.
//(for example a node might represent the position of an item type
//such as health, thereby enabling a search algorithm to search a graph
//for that item type)

class Node 
{		
	friend class UndirectedGraph;
	friend class AStar;	
	
	public:				
		Node()
		{						
			parent = NULL;
		}

		~Node()
		{			
			parent = NULL;
			delete parent;
		}

		// parameters
		// location: is a key point in the map for the enemy to go to
		// data: for any extra information that the enemy needs to know like maybe the player's state
		Node( Vector2D pos) : m_vPosition(pos)
		{
			m_vPosition = pos;
			parent = NULL;			
		}

		// parameters
		// location: is a key point in the map for the enemy to go to
		// data: for any extra information that the enemy needs to know like maybe the player's state
		Node( Vector2D pos, Node par) 
		{ 			
			m_vPosition = pos;
			parent = NULL;			
		}	

		Vector2D getPosition() const
		{
			return m_vPosition;
		}
		
		string toString()
		{			
			string s;
			stringstream out;
			out << "Node " << ID << ": (" << m_vPosition.x << ", " << m_vPosition.y << ")";
			s = out.str();
			return s;
		}

		Node *parent;
		Vector2D m_vPosition;
		int ID;
};	

class WeightedEdge
{	
	friend class UndirectedGraph;
	public:
		WeightedEdge() {};
		WeightedEdge(int from, int to) {
			fromIndex = from;
			toIndex = to;
		};

	private:
		
		int fromIndex;
		int toIndex;
		double weight;
};


class UndirectedGraph
{
	friend class AStar;
	friend class SubCoreMap;
	public:	
		UndirectedGraph()
		{
			m_maxVerts = 0;
			closestNodeIndex = 0;
		}

		~UndirectedGraph()
		{			
			m_vertices.clear();		
			for(Uint32 i = 0; i < m_adjList.size(); i++)
				m_adjList[i].clear();
			m_adjList.clear();
		}
	
		Node addNode(const Vector2D pos)
		{
			Node node(pos);
			node.ID = m_maxVerts;
			m_maxVerts++;
			std::vector< int > nodeIndices;
			
			m_vertices.push_back( node );			
			m_adjList.push_back( nodeIndices );
			
			return node;
		}	

		double calculateCost(int from, int to)
		{
			Vector2D vec = m_vertices[to].getPosition() - m_vertices[from].getPosition();
			double cost = vec.Length();
			return cost;
		}

		double calculateCost(Node start, Node end)
		{
			Vector2D vec = start.getPosition() - end.getPosition();
			double cost = vec.Length();
			return cost;
		}	

		void addEdge( int from, int to )
		{
			double weight = calculateCost(from, to);
			bool found = false;
			for (unsigned int i = 0; i < m_adjList[from].size(); i++)
			{
				if (m_adjList[from][i] == to)
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				m_adjList[from].push_back(to);
			}
			found = false;
			for (unsigned int i = 0; i < m_adjList[to].size(); i++)
			{
				if (m_adjList[to][i] == from)
				{
					found = true;
					break;
				}
			}
			if (!found)
			{
				m_adjList[to].push_back(from);
			}
			
			WeightedEdge edge(from,to);
			edges.push_back(edge);
			edge.weight = weight;
		}		

		std::vector< Node > getVertices()
		{
			return m_vertices;
		}

	private:
	
		std::vector< WeightedEdge > edges;
		std::vector< Node > m_vertices;
		int closestNodeIndex;	

		int m_maxVerts;		
		std::vector< std::vector<int> > m_adjList; // adjacency list

		int GetClosestNodeToPosition( Vector2D pos ) 
		{		
			double closestNodeLength = (double) INT_MAX;
			closestNodeIndex = 0;					
			
			for (int i = 0; i < m_maxVerts; i++ )
			{				
				Node vertex = m_vertices[i];
				Vector2D vec = vertex.getPosition() - pos;
				if (vec.Length() < closestNodeLength )
				{
					closestNodeLength = vec.Length();
					closestNodeIndex = i;
				}		
			}
			return closestNodeIndex;
		}			
};

#endif
