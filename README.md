# Social Network Analyzer

A C++ console application that models and analyzes social networks using **Object-Oriented Programming** and **Graph Algorithms**.

---

## Features

- Add / Remove users
- Connect / Disconnect users with friendship strength
- Display full network (adjacency list)
- Search user by name
- Find shortest path between two users (BFS & Dijkstra)
- Friend suggestions based on mutual friends
- Community detection (connected components)
- Influence ranking (degree centrality)
- Auto save & load network from file

---

## Algorithms Used

| Algorithm | Use Case | Complexity |
|---|---|---|
| BFS | Shortest path (hops), connectivity check | O(V + E) |
| DFS | Graph exploration, cycle detection | O(V + E) |
| Dijkstra | Shortest weighted path | O((V + E) log V) |
| Degree Centrality | Influence ranking | O(V log V) |
| Connected Components | Community detection | O(V + E) |

---

## OOP Structure

| Class | Responsibility |
|---|---|
| `User` | Stores user data (id, name, age) |
| `Edge` | Represents a connection between two users |
| `Graph` | Core data structure — adjacency list |
| `SocialNetwork` | Inherits Graph — high-level operations |
| `Analyzer` | All graph algorithms (static methods) |
| `FileManager` | Save & load network from file |
| `Menu` | Console interface |

---

## Project Structure

```
SocialNetworkAnalyzer/
├── include/
│   ├── User.h
│   ├── Edge.h
│   ├── Graph.h
│   ├── SocialNetwork.h
│   ├── Analyzer.h
│   ├── FileManager.h
│   └── Menu.h
├── src/
│   ├── User.cpp
│   ├── Edge.cpp
│   ├── Graph.cpp
│   ├── SocialNetwork.cpp
│   ├── Analyzer.cpp
│   ├── FileManager.cpp
│   ├── Menu.cpp
│   └── main.cpp
├── network.txt
├── Makefile
└── README.md
```

---

## How to Run

### Using Makefile (Linux / MinGW)
```bash
make
./social_network
```

### Using g++ directly
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o social_network
./social_network
```

### Using Visual Studio 2022
1. Open Visual Studio → Create new **Empty Project** (C++)
2. Add all `.h` files to **Header Files**
3. Add all `.cpp` files to **Source Files**
4. Press `Ctrl + F5` to build and run

---

## Data File Format

The network is saved/loaded from `network.txt`:

```
USERS
1,Ahmed,22
2,Mohamed,25
...
EDGES
1,2,0.9
1,3,0.7
...
```

---

## Skills Demonstrated

- Object-Oriented Programming (Encapsulation, Inheritance, Abstraction)
- Graph Data Structure (Adjacency List)
- BFS / DFS traversal
- Dijkstra's shortest path algorithm
- File I/O
- STL containers (unordered_map, vector, queue, stack, priority_queue)

---

## Language & Tools

- **Language:** C++17
- **IDE:** Visual Studio 2022
- **Compiler:** MSVC / g++
