#pragma once
#include <iostream>
#include <random>
#include <list>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <stack>

using namespace std;

// adjecenty list implimentation in a subclass
class GraphList {
	map <int, set<int>> adjacenyList;
	map <int, bool> visited;
	int size;

public:
	// Constructor
	GraphList(int s) { size = s; }

	map <int, set<int>> getMap() {
		return adjacenyList;
	}

	int getSize() {
		return size;
	}

	void addDirectedEdge(int source, int destination)  {
		adjacenyList[source].insert(destination);
	}
	void addUndirectedEdge(int source, int destination)  {
		adjacenyList[source].insert(destination);
		adjacenyList[destination].insert(source);
	}
	void removeDirectedEdge(int source, int destination)  {
		adjacenyList[source].erase(destination);
	}
	void removeUndirectedEdge(int source, int destination)  {
		adjacenyList[source].erase(destination);
		adjacenyList[destination].erase(source);
	}
	void SetVisited(int node) {
		visited[node] = true;
	}
	bool getVisited(int node) {
		return visited[node];
	}

	void print()  {
		cout << "Adjacency list for the Graph: " << endl;
		// Iterate over each vertex
		for (auto i : adjacenyList) {
			// Print the vertex
			cout << i.first << " -> ";
			// Iterate over the connected vertices
			for (auto j : i.second) {
				// Print the connected vertex
				cout << j << " ";
			}
			cout << endl;
		}
	}
};
