# C++ Code Explanation – Smart Campus Navigation System
**Horus University (HUE) – Data Structures Course**

This document provides a clear, simple, step-by-step explanation of the entire C++ codebase. It is written in plain English so that any student in our 4-person team can easily read, understand, and explain every file to the professor during project discussion.

---

## 1. Project Overview & Architecture

The project consists of three main layers:
1. **Data Structures Layer**: Custom implementations of Linked List, Queue, and Stack using raw pointers.
2. **Graph & Navigation Layer**: Graph representation with custom linked-list adjacency lists, Breadth-First Search (BFS), and Dijkstra's shortest-path algorithm without heaps.
3. **Application & Interface Layer**: External CSV dataset loading (`CampusData`), desktop graphical user interface (`MainWindow`), and WebAssembly bindings (`wasm_bindings.cpp`).

```
SmartCampusNavigation/
├── include/                 # Header files (class definitions and function prototypes)
│   ├── LinkedList.h         # EdgeNode struct and custom LinkedList class
│   ├── Queue.h              # QueueNode struct and custom Queue class
│   ├── Stack.h              # StackNode struct and custom Stack class
│   ├── Graph.h              # NodeInfo struct and Graph class
│   ├── Dijkstra.h           # RouteResult struct and Dijkstra algorithm class
│   ├── CampusData.h         # External CSV dataset loader and query functions
│   └── MainWindow.h         # Win32 + GDI+ desktop user interface class
├── src/                     # Implementation files (all use "using namespace std;")
│   ├── LinkedList.cpp       # Linked list methods (insert, remove, find, clear)
│   ├── Queue.cpp            # FIFO Queue methods (enqueue, dequeue, peek)
│   ├── Stack.cpp            # LIFO Stack methods (push, pop, peek)
│   ├── Graph.cpp            # Graph adjacency lists, edge insertion, and BFS
│   ├── Dijkstra.cpp         # Linear-scan Dijkstra without heap + Stack backtracking
│   ├── CampusData.cpp       # CSV parsing for nodes and edges
│   ├── MainWindow.cpp       # Canvas rendering, route overlay, controls
│   ├── main.cpp             # Desktop application entry point
│   └── wasm_bindings.cpp    # C-linkage functions for WebAssembly
├── data/                    # CSV data files
│   ├── campus_nodes.csv     # 64 campus nodes (ID, Code, NameEn, NameAr, X, Y, Type)
│   └── campus_edges.csv     # Pedestrian walkways (From, To, DistanceMeters, Status)
└── tests/
    └── test_graph.cpp       # Comprehensive 10-suite unit and integration tests
```

---

## 2. File-by-File Detailed Explanation

### 1. `include/LinkedList.h` & `src/LinkedList.cpp`
- **Purpose**: Implements a custom singly linked list used as the adjacency list for each vertex in our graph.
- **Why we built it**: Standard courses forbid using `std::vector` alone for adjacency lists. We need to demonstrate low-level pointer management.
- **Key Struct - `EdgeNode`**:
  ```cpp
  struct EdgeNode {
      int destination;     // Neighbor node ID
      double distance;     // Walking distance in meters
      EdgeNode* next;      // Pointer to the next neighbor in list
  };
  ```
- **Key Functions in `LinkedList`**:
  - `LinkedList()`: Sets `head = nullptr` and `count = 0`.
  - `~LinkedList()`: Automatically calls `clear()` to delete all nodes and avoid memory leaks.
  - `insert(destination, distance)`: If the neighbor is already present, updates its distance. Otherwise, allocates a new `EdgeNode` with `new` and inserts it at the front ($O(1)$ constant time).
  - `remove(destination)`: Traverses the list with two pointers (`curr` and `prev`) to remove a specific neighbor.
  - `find(destination)`: Linear search through the linked list to find a neighbor node.
  - `clear()`: Iterates through the list, storing the `next` pointer and deleting the current node with `delete curr`.

---

### 2. `include/Queue.h` & `src/Queue.cpp`
- **Purpose**: Implements a custom First-In, First-Out (FIFO) Queue using a singly linked list.
- **Why we built it**: Required for Breadth-First Search (BFS) graph connectivity checking.
- **Key Struct - `QueueNode`**:
  ```cpp
  struct QueueNode {
      int data;            // Node ID stored
      QueueNode* next;     // Pointer to next item
  };
  ```
- **Key Functions in `Queue`**:
  - `enqueue(int value)`: Creates a new `QueueNode`. If the queue is empty, both `frontNode` and `rearNode` point to it. Otherwise, `rearNode->next = newNode` and `rearNode = newNode`. This is an $O(1)$ operation.
  - `dequeue()`: Removes the front node. Throws an error if the queue is empty. Updates `frontNode = frontNode->next`, deletes the old front node, and decrements `count`. This is an $O(1)$ operation.
  - `peek()`: Returns `frontNode->data` without removing it.
  - `isEmpty()`: Returns `true` if `frontNode == nullptr`.

---

### 3. `include/Stack.h` & `src/Stack.cpp`
- **Purpose**: Implements a custom Last-In, First-Out (LIFO) Stack using a singly linked list.
- **Why we built it**: When Dijkstra finishes, backtracking from the destination back to the start gives the route in **reverse order**. By pushing each node onto the Stack and then popping them, the route is reversed into forward chronological order!
- **Key Struct - `StackNode`**:
  ```cpp
  struct StackNode {
      int data;            // Node ID stored
      StackNode* next;     // Pointer to the node underneath
  };
  ```
- **Key Functions in `Stack`**:
  - `push(int value)`: Allocates `new StackNode(value, topNode)` and updates `topNode = newNode`. Runs in $O(1)$ time.
  - `pop()`: Stores the value from `topNode`, moves `topNode = topNode->next`, calls `delete` on the old top node, and returns the value. Runs in $O(1)$ time.
  - `peek()`: Returns `topNode->data`.
  - `isEmpty()`: Returns `true` if `topNode == nullptr`.

---

### 4. `include/Graph.h` & `src/Graph.cpp`
- **Purpose**: Represents the campus pedestrian network.
- **How it works**:
  - Contains a dynamic array of custom `LinkedList` objects:
    ```cpp
    LinkedList* adjList; // Array of capacity size
    ```
  - Contains a dynamic array of node metadata:
    ```cpp
    NodeInfo* nodes;     // Array storing ID, Code, NameEn, NameAr, X, Y, Type
    ```
- **Key Functions in `Graph`**:
  - `addNode(id, code, nameEn, nameAr, x, y, type)`: Stores building/square metadata.
  - `addEdge(from, to, distance, bidirectional)`: Calls `adjList[from].insert(to, distance)`. Because pedestrian paths are two-way, it also calls `adjList[to].insert(from, distance)`.
  - `isConnectedBFS(start, target)`: Uses our custom `Queue` to perform BFS traversal:
    1. Marks `visited[start] = true` and calls `queue.enqueue(start)`.
    2. While the queue is not empty, dequeues `current`.
    3. If `current == target`, returns `true`.
    4. Traverses all neighbors via `adjList[current].getHead()`, enqueuing any unvisited neighbors.
    5. Returns `false` if the queue becomes empty without reaching `target`.
  - `getEdgeDistance(from, to)`: Queries the linked list to find the distance between two connected nodes.

---

### 5. `include/Dijkstra.h` & `src/Dijkstra.cpp`
- **Purpose**: Computes the shortest pedestrian path between any two locations.
- **Why NO Heap / Priority Queue?**:
  Our university course has not covered binary heaps or priority queues yet. Therefore, Dijkstra is implemented using **arrays and linear minimum selection**.
- **Step-by-Step Execution**:
  1. **Validation & Special Case**:
     - If IDs are invalid, returns not found.
     - If `startNode == destNode`, returns immediately with `distance = 0.0` and the instruction *"You are already at your destination!"*.
  2. **Initialization**:
     - `dist[]` array initialized to `INF` ($\infty$).
     - `visited[]` array initialized to `false`.
     - `parent[]` array initialized to `-1`.
     - `dist[startNode] = 0.0`.
  3. **Linear Minimum Search**:
     - Loops at most $n$ times.
     - In each iteration, performs a simple loop across all $v \in [0, n-1]$ to find the unvisited node `u` with the smallest `dist[u]`.
     - Marks `visited[u] = true`.
     - If `u == destNode`, breaks early!
  4. **Edge Relaxation**:
     - Walks through `graph.getNeighbors(u)` (the custom `LinkedList`):
       ```cpp
       if (!visited[v] && dist[u] + weight < dist[v]) {
           dist[v] = dist[u] + weight;
           parent[v] = u; // Record how we reached v
       }
       ```
  5. **Stack Route Reconstruction**:
     - If `dist[destNode] == INF`, the destination cannot be reached.
     - Otherwise, starts from `destNode` and pushes into our custom `Stack`:
       ```cpp
       Stack pathStack;
       int curr = destNode;
       while (curr != -1) {
           pathStack.push(curr);
           if (curr == startNode) break;
           curr = parent[curr];
       }
       ```
     - Popping from `pathStack` produces the path from Start to Destination in correct chronological order!
  6. **Human-Readable Directions**:
     - Formats directions with meters, noting whether the student is walking to a building, crossing a square, or passing through a gate.
  7. **Clean Memory**:
     - Deallocates `delete[] dist`, `delete[] visited`, `delete[] parent`.

---

### 6. `include/CampusData.h` & `src/CampusData.cpp`
- **Purpose**: Reads `campus_nodes.csv` and `campus_edges.csv` and populates the `Graph`.
- **Key Functions**:
  - `resolveFilePath(path)`: Checks candidate folders (`./data/`, `../data/`, etc.) so the app runs smoothly from anywhere.
  - `loadCampus(graph, nodesFile, edgesFile)`:
    - Parses lines by comma `,`.
    - Converts strings with `stoi` and `stod`.
    - Adds every building and verified pedestrian connection into the graph.
  - `getSelectableLocations(graph)`: Filters out internal path junctions, returning only named buildings, gates, squares, and cafes for user dropdowns.

---

### 7. `include/MainWindow.h` & `src/MainWindow.cpp`
- **Purpose**: Modern Windows desktop GUI using Win32 API and GDI+.
- **Key Features**:
  - **Double Buffering**: Renders to an offscreen memory DC before blitting to screen, eliminating all screen flicker.
  - **Proportional Map Scaling**: Automatically scales the approved $1448 \times 1086$ campus map with letterboxing so buildings are never distorted.
  - **Vector Path Overlay**: Draws a glowing 2-layer route (purple glow + cyan core) directly over the original map without altering the image file.
  - **Interactive Controls**: Dropdown selects, quick swap button (⇄), "Find Route", "Reset", live distance & walking time cards, and turn-by-turn directions.
  - **Mouse Interaction**: Click any building to select it as Start (left click) or Destination (right click).

---

### 8. `src/main.cpp`
- **Purpose**: Entry point for the Windows application.
- Initializes Windows Common Controls and calls `app.Initialize()`.
- Runs the Win32 message loop `app.Run()`.

---

### 9. `src/wasm_bindings.cpp`
- **Purpose**: Exposes C-linkage functions (`extern "C"`) so the C++ navigation logic can be compiled with Emscripten into WebAssembly (`.wasm`) for the web version.
- Exposes `initCampusFromData()` and `calculateRouteWasm()`.

---

## 3. How Pointers and Memory Management Are Handled

1. **Adjacency List Pointers**:
   `LinkedList* adjList = new LinkedList[capacity];` allocates an array of linked lists. Each `LinkedList` contains `EdgeNode* head`.
2. **Dynamic Linked Nodes**:
   Nodes are created dynamically with `new EdgeNode(...)`, `new QueueNode(...)`, and `new StackNode(...)`.
3. **Deallocation & Zero Memory Leaks**:
   Every custom class implements a destructor:
   - `~LinkedList()` loops through all nodes and calls `delete curr`.
   - `~Queue()` calls `dequeue()` until empty.
   - `~Stack()` calls `pop()` until empty.
   - `~Graph()` calls `delete[] adjList;` and `delete[] nodes;`.
4. **Copy Semantics (Rule of Three)**:
   Custom copy constructors and `operator=` are implemented for `LinkedList`, `Queue`, and `Stack` to ensure deep copying if an object is copied.
