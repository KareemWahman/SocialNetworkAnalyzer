#pragma once
#include "Graph.h"
#include <vector>
#include <unordered_map>

class Analyzer {
public:
   
   
	///used in isConnected 
	///Returns a vector of userIds in the order they were visited.
    static vector<int> BFS(Graph& graph, int startId);


	///used in  detectCommunities
	///Returns a vector of userIds in the order they were visited.
    static vector<int> DFS(Graph& graph, int startId);

	///Returns the shortest path from startId to endId using BFS.
	///If no path exists, returns an empty vector.
    static vector<int> shortestPath(Graph& graph, int startId, int endId);

	///used in shortestPath(wighted paths) 
	///Returns the shortest path from startId to endId using Dijkstra's algorithm.
    static vector<int> dijkstra(Graph& graph, int startId, int endId);

	static vector<pair<int, int>> degreeCentrality(Graph& graph);

	
    static bool isConnected(Graph& graph, int userId1, int userId2);


    static void printPath(Graph& graph, const vector<int>& path);


    static vector<pair<int, int>> suggestFriends(Graph& graph, int userId);

    static vector<vector<int>> detectCommunities(Graph& graph);

    static vector<int> mutualFriends(Graph& graph, int userId1, int userId2);

    static void printInfluenceRank(Graph& graph);


};
