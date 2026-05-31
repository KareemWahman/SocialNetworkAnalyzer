#include "Analyzer.h"
#include <iostream>
#include <queue>
#include <stack>
#include <unordered_set>
#include <algorithm>
#include <climits>
#include <iomanip>


vector<int> Analyzer::BFS(Graph& graph, int startId) {
    vector<int> visited_order;
    unordered_set<int> visited;
    queue<int> q;

    q.push(startId);
    visited.insert(startId);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        visited_order.push_back(current);

        for (auto& [neighborId, weight] : graph.getNeighbors(current)) {
            if (visited.find(neighborId) == visited.end()) {
                visited.insert(neighborId);
                q.push(neighborId);
            }
        }
    }
    return visited_order;
}

///Itrative DFS using stack
vector<int> Analyzer::DFS(Graph& graph, int startId) {
    vector<int> visited_order;
    unordered_set<int> visited;
    stack<int> s;

    s.push(startId);

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (visited.find(current) != visited.end()) continue;

        visited.insert(current);
        visited_order.push_back(current);

        for (auto& [neighborId, weight] : graph.getNeighbors(current)) {
            if (visited.find(neighborId) == visited.end()) {
                s.push(neighborId);
            }
        }
    }
    return visited_order;
}

vector<int> Analyzer::shortestPath(Graph& graph, int startId, int endId) {
    if (startId == endId) return {startId};

    unordered_map<int, int> parent; 
    unordered_set<int> visited;
    queue<int> q;

    q.push(startId);
    visited.insert(startId);
    parent[startId] = -1;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (current == endId) {
           
            vector<int> path;
            int node = endId;
            while (node != -1) {
                path.push_back(node);
                node = parent[node];
            }
            reverse(path.begin(), path.end());
            return path;
        }

        for (auto& [neighborId, weight] : graph.getNeighbors(current)) {
            if (visited.find(neighborId) == visited.end()) {
                visited.insert(neighborId);
                parent[neighborId] = current;
                q.push(neighborId);
            }
        }
    }
    return {}; 
}

vector<int> Analyzer::dijkstra(Graph& graph, int startId, int endId) {
   
    unordered_map<int, double> dist;
    unordered_map<int, int> parent;

    for (auto& [id, user] : graph.getAllUsers()) {
        dist[id] = INT_MAX;
    }
    dist[startId] = 0;
    parent[startId] = -1;

    // Min-heap: (distance, userId)
    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<>> pq;

    pq.push({0, startId});

    while (!pq.empty()) {
        auto [d, current] = pq.top();
        pq.pop();

        if (current == endId) break;

        for (auto& [neighborId, weight] : graph.getNeighbors(current)) {
            double newDist = dist[current] + weight;
            if (newDist < dist[neighborId]) {
                dist[neighborId] = newDist;
                parent[neighborId] = current;
                pq.push({newDist, neighborId});
            }
        }
    }

    
    if (dist[endId] == INT_MAX) return {}; // no path

    vector<int> path;
    int node = endId;
    while (node != -1) {
        path.push_back(node);
        node = parent[node];
    }
    reverse(path.begin(), path.end());
    return path;
}

vector<pair<int, int>> Analyzer::degreeCentrality(Graph& graph) {
    vector<pair<int, int>> result;

    for (auto& [id, user] : graph.getAllUsers()) {
        int degree = graph.getNeighbors(id).size();
        result.push_back({id, degree});
    }

    // Sort by degree descending
    sort(result.begin(), result.end(),
        [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.second > b.second;
        });

    return result;
}

bool Analyzer::isConnected(Graph& graph, int userId1, int userId2) {
    auto visited = BFS(graph, userId1);
    for (int id : visited) {
        if (id == userId2) return true;
    }
    return false;
}

void Analyzer::printPath(Graph& graph, const vector<int>& path) {
    if (path.empty()) {
        cout << "No path found.\n";
        return;
    }
    for (int i = 0; i < path.size(); i++) {
        User* user = graph.getUser(path[i]);
        if (user) cout << user->getName();
        if (i < path.size() - 1) cout << " --> ";
    }
    cout << "\n";
}

vector<int> Analyzer::mutualFriends(Graph& graph, int userId1, int userId2) {
    vector<int> mutual;
    auto neighbors1 = graph.getNeighbors(userId1);
    auto neighbors2 = graph.getNeighbors(userId2);

    for (auto& [n1, w1] : neighbors1) {
        for (auto& [n2, w2] : neighbors2) {
            if (n1 == n2) {
                mutual.push_back(n1);
            }
        }
    }
    return mutual;
}

vector<pair<int, int>> Analyzer::suggestFriends(Graph& graph, int userId) {
    unordered_map<int, int> mutualCount;

   
    auto myFriends = graph.getNeighbors(userId);
    unordered_set<int> myFriendSet;
    myFriendSet.insert(userId);
    for (auto& [id, w] : myFriends) myFriendSet.insert(id);

     for (auto& [friendId, w1] : myFriends) {
        for (auto& [friendOfFriend, w2] : graph.getNeighbors(friendId)) {
    
            if (myFriendSet.find(friendOfFriend) == myFriendSet.end()) {
                mutualCount[friendOfFriend]++;
            }
        }
     }

    
    vector<pair<int, int>> suggestions(mutualCount.begin(), mutualCount.end());
    sort(suggestions.begin(), suggestions.end(),
        [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.second > b.second;
        });

    return suggestions;
}

vector<vector<int>> Analyzer::detectCommunities(Graph& graph) {
    unordered_set<int> visited;
    vector<vector<int>> communities;

    for (auto& [id, user] : graph.getAllUsers()) {
        if (visited.find(id) == visited.end()) {
           
            vector<int> community;
            queue<int> q;
            q.push(id);
            visited.insert(id);

            while (!q.empty()) {
                int current = q.front();
                q.pop();
                community.push_back(current);

                for (auto& [neighborId, w] : graph.getNeighbors(current)) {
                    if (visited.find(neighborId) == visited.end()) {
                        visited.insert(neighborId);
                        q.push(neighborId);
                    }
                }
            }
            communities.push_back(community);
        }
    }
    return communities;
}

void Analyzer::printInfluenceRank(Graph& graph) {
    auto centrality = degreeCentrality(graph);
    cout << "\n[Influence Rank]\n";
    cout << "Rank | User       | Connections | Reachable\n";
    cout << "-----|------------|-------------|----------\n";
    int rank = 1;
    for (auto& [id, degree] : centrality) {
        User* u = graph.getUser(id);
        int reachable = BFS(graph, id).size() - 1; // exclude self
        if (u)
            cout << setw(4) << rank++ << "  | "
            << u->getName() << string(10 - u->getName().size(), ' ')
            << " | " << "     " << degree << "       | "
            << reachable << "\n";
    }
}
