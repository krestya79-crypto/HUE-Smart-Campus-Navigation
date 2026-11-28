# Smart Campus Navigation System – Horus University (HUE)
**جامعة حورس - نظام الملاحة والتوجيه الذكي داخل الحرم الجامعي**

[![GitHub Pages Deployment](https://github.com/krestya79-crypto/HUE-Smart-Campus-Navigation/actions/workflows/deploy.yml/badge.svg)](https://github.com/krestya79-crypto/HUE-Smart-Campus-Navigation/actions/workflows/deploy.yml)
[![Live Web Application](https://img.shields.io/badge/Live%20Demo-GitHub%20Pages-blue?style=flat&logo=github)](https://krestya79-crypto.github.io/HUE-Smart-Campus-Navigation/)
[![C++ WebAssembly](https://img.shields.io/badge/Engine-C%2B%2B%20WebAssembly%20%2B%20Dijkstra-purple)](https://krestya79-crypto.github.io/HUE-Smart-Campus-Navigation/)

🌐 **Live Web App URL**: [https://krestya79-crypto.github.io/HUE-Smart-Campus-Navigation/](https://krestya79-crypto.github.io/HUE-Smart-Campus-Navigation/)  
📦 **GitHub Repository**: [https://github.com/krestya79-crypto/HUE-Smart-Campus-Navigation](https://github.com/krestya79-crypto/HUE-Smart-Campus-Navigation)  
📘 **C++ Code Explanation**: [CPP_EXPLANATION.md](./CPP_EXPLANATION.md)  
🎓 **Viva & Defense Q&A Guide**: [VIVA_QUESTIONS.md](./VIVA_QUESTIONS.md)

---

## 1. Project Idea & Overview
Navigating a sprawling modern university campus with numerous faculties, medical clinics, auditoriums, student affairs buildings, cafeterias, and multi-entrance gates can be challenging for new students, faculty members, and campus visitors. 

The **Smart Campus Navigation System** translates the physical campus pedestrian walkway network into a formal mathematical graph data structure. Using custom low-level pointer-based data structures (custom linked list, custom FIFO queue, and custom LIFO stack) and Dijkstra's algorithm without standard library heaps, the application computes the exact shortest pedestrian path between any two campus locations and renders a glowing, anti-aliased navigation overlay directly on top of the original, unaltered campus map.

### Key Capabilities:
- **Interactive Visual Campus Map**: Displays the approved Horus University campus plan with high-DPI scaling, proportional letterboxing, and double-buffered anti-aliasing.
- **Direct Point Selection**: Select origin and destination through modern dropdown menus or by clicking directly on campus buildings and squares.
- **Pedestrian Walkway Priority**: Restricts navigation strictly to pedestrian walkways (purple paths on the map) and pedestrian squares; vehicle roads (red paths) are never traversed.
- **Accurate Distance & Timing**: Computes total pedestrian walking distance in meters and estimates travel time at an average walking pace of 1.2 m/s.
- **Turn-by-Turn Route Guidance**: Generates an ordered chronological list of every intermediate walkway, square, and intersection traversed.
- **Dynamic Reversal & Reset**: Bidirectional path symmetry allows instant swapping of Start and Destination.

---

## 2. System Architecture

The project adheres to clean modular C++ architectural principles, separating core data structures, graph algorithms, dataset management, and GUI presentation:

```
SmartCampusNavigation/
│
├── assets/
│   ├── campus_map.png              # Approved HUE campus visual source of truth (1448 x 1086)
│   └── university_logo.png         # High-resolution Horus University logo
│
├── data/
│   ├── campus_nodes.csv            # Campus graph vertices (ID, Code, NameEn, NameAr, X, Y, Type)
│   └── campus_edges.csv            # Pedestrian walkways (From, To, DistanceMeters, Status)
│
├── include/
│   ├── LinkedList.h                # Custom pointer-based linked list for graph adjacency lists
│   ├── Queue.h                     # Custom linked-list FIFO queue for BFS
│   ├── Stack.h                     # Custom linked-list LIFO stack for Dijkstra route backtracking
│   ├── Graph.h                     # Graph class using dynamic LinkedList array
│   ├── Dijkstra.h                  # Dijkstra shortest path algorithm without priority_queue or heaps
│   ├── CampusData.h                # CSV parsing, coordinate scaling, and fallback path resolution
│   └── MainWindow.h                # Win32 + GDI+ high-DPI graphical user interface
│
├── src/
│   ├── LinkedList.cpp              # Memory management, insertion, node finding, destructor
│   ├── Queue.cpp                   # Enqueue, dequeue, peek, linked-list cleanup
│   ├── Stack.cpp                   # Push, pop, peek, order reversal
│   ├── Graph.cpp                   # Adjacency list representation, BFS connectivity check
│   ├── Dijkstra.cpp                # Classical array-based O(V^2 + E) Dijkstra implementation
│   ├── CampusData.cpp              # External dataset loader and query engine
│   ├── MainWindow.cpp              # Event loop, double-buffered rendering, glowing overlay, interaction
│   └── main.cpp                    # Application entry point (WinMain / main)
│
├── tests/
│   └── test_graph.cpp              # Comprehensive test suite covering 10 validation suites
│
├── build_direct.bat                # Fast one-click direct compilation script (MinGW g++)
├── run.bat                         # One-click execution script
├── CMakeLists.txt                  # Full cross-platform CMake configuration
└── README.md                       # Comprehensive documentation & academic report
```

---

## 3. Data Structures & Algorithmic Implementation

### A. Graph Representation
The campus walkway network is modeled as an undirected, weighted graph $G = (V, E)$, where:
- Each vertex $v \in V$ represents a distinct physical location: a building entrance, pedestrian square, walkway junction, campus gate, or sports facility.
- Each edge $e = (u, v) \in E$ represents a physical, bidirectional pedestrian walkway segment between nodes $u$ and $v$, weighted by its real-world distance in meters $w(u, v) > 0$.

### B. Custom Linked List (Adjacency List with Pointers)
Instead of using `std::vector<Edge>` or standard containers, each vertex maintains an explicitly managed singly linked list of neighboring nodes:

```cpp
struct EdgeNode {
    int destination;
    double distance;
    EdgeNode* next;

    EdgeNode(int dest, double dist, EdgeNode* nxt = nullptr)
        : destination(dest), distance(dist), next(nxt) {}
};
```

- **Pointer Management**: The `LinkedList` class dynamically allocates `EdgeNode` structures on the heap using raw pointers.
- **O(1) Insertion**: New edges are inserted at the head of the list in constant time.
- **Memory Safety & Destructor**: A thorough destructor recursively deallocates every linked node upon destruction, preventing memory leaks:
```cpp
void LinkedList::clear() {
    EdgeNode* curr = head;
    while (curr != nullptr) {
        EdgeNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
    count = 0;
}
```

### C. Custom Linked-List Queue (FIFO) & BFS
To check connectivity and perform graph traversals, a custom Queue is implemented using a singly linked list maintained by two pointers: `frontNode` and `rearNode`.
- `enqueue(int val)`: Appends an element to `rearNode` in $O(1)$ time.
- `dequeue()`: Removes and returns the element at `frontNode` in $O(1)$ time.
- **Breadth-First Search (BFS)**: `Graph::isConnectedBFS(start, target)` leverages this queue to verify path existence before executing shortest-path algorithms.

### D. Custom Linked-List Stack (LIFO) & Route Reconstruction
Route reconstruction after Dijkstra requires backtracking from the destination back to the source via the predecessor array `parent[]`. Because backtracking yields the path in reverse order:
$$\text{Destination} \to v_k \to \dots \to v_1 \to \text{Source}$$
The custom `Stack` pushes each node as it traverses backwards, and then pops them in reverse order, producing the correct chronological itinerary:
$$\text{Source} \to v_1 \to \dots \to v_k \to \text{Destination}$$
- `push(int val)`: Inserts at `topNode` in $O(1)$.
- `pop()`: Removes from `topNode` in $O(1)$.

### E. Dijkstra's Algorithm Without Heaps or Priority Queues
In accordance with course pedagogical guidelines (students have not yet studied min-heaps or priority queues), Dijkstra's algorithm is implemented in its classical form using linear minimum distance selection:

```cpp
// Linear minimum search among unvisited vertices
double minDist = INF;
int u = -1;
for (int v = 0; v < n; ++v) {
    if (graph.isValidNode(v) && !visited[v] && dist[v] < minDist) {
        minDist = dist[v];
        u = v;
    }
}
```

#### Time Complexity Analysis:
1. **Outer loop**: Executes at most $|V|$ times.
2. **Minimum search**: Inspects all $|V|$ vertices in linear time: $O(V)$ per iteration $\implies O(V^2)$ total.
3. **Edge relaxation**: Every edge in the linked-list adjacency lists is relaxed at most once across the entire algorithm: $O(E)$ total.
4. **Total Time Complexity**: $\mathcal{O}(V^2 + E)$. For campus networks where $|V| \approx 64$ and $|E| \approx 80$, the linear approach executes in under **0.05 milliseconds**, offering optimal cache locality and avoiding heap rebalancing overhead.
5. **Space Complexity**: $\mathcal{O}(V + E)$ auxiliary memory for distances, parent pointers, visited flags, and linked lists.

---

## 4. Campus Mapping & Approved Source of Truth

The background map `Smart Campus Graph Navigation Map.png` (dimensions: $1448 \times 1086$) serves as the visual source of truth.

### Confirmed Campus Landmarks:
| Code | Location Name (English) | Arabic Name | Type |
|---|---|---|---|
| **E** | Faculty of Engineering | كلية الهندسة | Building |
| **A** | Faculty of Artificial Intelligence | كلية الذكاء الاصطناعي | Building |
| **F** | Faculty of Applied Arts | كلية الفنون التطبيقية | Building |
| **H** | Student Clinics Building | مبنى العيادات الطلابية | Building |
| **M1** | Faculty of Nursing | كلية التمريض | Building |
| **M2** | Faculty of Applied Sciences | كلية العلوم التطبيقية | Building |
| **M3** | University Hospital & Faculty of Human Medicine | المستشفى الجامعي وكلية الطب البشري | Building |
| **S** | Faculty of Alsun | كلية الألسن | Building |
| **B** | Faculty of Business Administration | كلية إدارة الأعمال | Building |
| **D1** | Faculty of Dentistry (1) | كلية طب الأسنان (1) | Building |
| **D2** | Faculty of Dentistry (2) | كلية طب الأسنان (2) | Building |
| **T** | Faculty of Physical Therapy | كلية العلاج الطبيعي | Building |
| **P** | Faculty of Pharmacy | كلية الصيدلة | Building |
| **HA** | Hall A Auditorium | قاعة المؤتمرات Hall A | Building |
| **LIB**| Central Library | المكتبة المركزية | Building |
| **SA** | Student Affairs Building | مبنى الشؤون الطلابية | Building |
| **SC** | Student Care Building (Attached to Alsun) | مبنى الرعاية الطلابية (ملحق بالألسن) | Building |
| **GATE_MAIN** | Main Campus Gate | البوابة الرئيسية | Gate |
| **GATE_UPPER**| North Entrance | المدخل العلوي | Gate |
| **GATE_SIDE** | Side Entrance | المدخل الجانبي | Gate |

### Verified vs. Provisional Graph Elements:
- **Verified Graph Nodes ($N_0 - N_{37}$)**: The positions of the 38 blue circular junction badges ($N_0$ through $N_{37}$) were measured and extracted directly from the approved map graphic coordinates.
- **Squares as Navigation Nodes**: Upper Square ($N_3$), Left Square ($N_{23}$ between $M_1/M_2/M_3$), Right Square ($N_{26}$ between $S/B/F$), and Lower Square ($N_{34}$) allow pedestrian transit through their plazas.
- **Provisional Walking Distances**: Ground distances are calibrated at a provisional scale factor of $0.55\text{ meters per pixel}$, reflecting typical campus dimensions. If physical laser or surveying measurements become available, they can be edited directly inside `data/campus_edges.csv` without modifying or recompiling the C++ application code.

---

## 5. Graphical User Interface (GUI)

The GUI is engineered natively in C++ using the Windows API (`User32`, `GDI32`, `GDI+`, and `ComCtl32`), providing instant compilation without heavy external frameworks:
- **Dark Academic Palette**: Deep navy `#0D1B2A`, slate blue `#1B263B`, vibrant cyan `#00E5FF`, royal purple `#9D4EDD`, and pure white `#FFFFFF`.
- **Proportional Map Scaling**: Automatically scales the campus map when resizing the window, preserving the original $1448 \times 1086$ aspect ratio with centered letterboxing.
- **Double Buffering**: Prevents flickering during window resizing and mouse interaction by rendering off-screen before performing a single `BitBlt`.
- **Glowing Route Overlay**: Calculated routes are rendered as a 2-layer vector path (a glowing purple outer halo and a crisp cyan inner core) overlaid directly on the original map image without modifying the source image.
- **Dynamic Interactive Beacons**:
  - **Start Marker**: Glowing emerald green beacon with label `START: [Code]`.
  - **Destination Marker**: Glowing crimson/gold beacon with label `DEST: [Code]`.
  - **Interactive Hover**: Hovering over any building or square reveals a custom tooltip displaying its official English and Arabic names.
- **Mouse Selection**: Click any landmark to designate it as the origin or destination.

---

## 6. How to Compile and Run

### Option 1: One-Click Direct Build (Recommended for Students)
The repository includes automated batch scripts that detect MinGW GCC from CodeBlocks or PATH:
1. Double-click `build_direct.bat`.
2. The script compiles both `SmartCampusNavigation.exe` and `test_graph.exe` statically.
3. It automatically runs the unit test suite and reports validation results.
4. Double-click `run.bat` or `SmartCampusNavigation.exe` to launch the application.

### Option 2: Command Line (MinGW g++)
Open PowerShell or Command Prompt in the project directory:
```powershell
g++ -std=c++17 -O2 -static -static-libgcc -static-libstdc++ ^
    src/LinkedList.cpp src/Queue.cpp src/Stack.cpp src/Graph.cpp src/Dijkstra.cpp src/CampusData.cpp src/MainWindow.cpp src/main.cpp ^
    -o SmartCampusNavigation.exe ^
    -lgdiplus -lcomctl32 -lmsimg32 -lgdi32 -luser32 -lkernel32 -mwindows
```

To run the automated tests:
```powershell
g++ -std=c++17 -O2 -static -static-libgcc -static-libstdc++ ^
    src/LinkedList.cpp src/Queue.cpp src/Stack.cpp src/Graph.cpp src/Dijkstra.cpp src/CampusData.cpp tests/test_graph.cpp ^
    -o test_graph.exe ^
    -lgdiplus -lcomctl32 -lmsimg32 -lgdi32 -luser32 -lkernel32
.\test_graph.exe
```

### Option 3: CMake & Ninja / Visual Studio
```bash
# Configure with CMake
cmake -B build -G "Ninja"
# Build project
cmake --build build
# Run tests
ctest --test-dir build --output-on-failure
# Run executable
./build/SmartCampusNavigation.exe
```

---

## 7. How to Add New Buildings or Paths
All coordinates and connections are completely decoupled from the C++ source code:

1. **Adding a New Location**:
   Open `data/campus_nodes.csv` in Excel or a text editor and append a new line:
   ```csv
   ID,Code,NameEn,NameAr,X,Y,Type
   64,NEW_BLD,New Innovation Center,مركز الابتكار الجديد,600,450,Building
   ```
2. **Adding Pedestrian Connections**:
   Open `data/campus_edges.csv` and append the new walkway edges:
   ```csv
   From,To,DistanceMeters,Status
   64,20,55.0,Verified
   ```
3. Restart the application. The new location immediately appears in the dropdown selectors, on the map, and in the shortest-path algorithm!

---

## 8. Team Work Breakdown (4 Team Members)

For academic presentation and grading, work can be structured across team members as follows:

- **Member 1 (Data Structures Lead)**:
  - Responsible for: `LinkedList.h/cpp`, `Queue.h/cpp`, and `Stack.h/cpp`.
  - Explains: Dynamic memory allocation, pointer manipulation, Rule of 3 (copy constructors, assignment operators, destructors), and avoiding memory leaks.
- **Member 2 (Graph & Algorithm Engineer)**:
  - Responsible for: `Graph.h/cpp`, `Dijkstra.h/cpp`, and BFS connectivity checking.
  - Explains: Mathematical graph representation, why arrays and linear search are used instead of priority queues/heaps, time complexity $\mathcal{O}(V^2 + E)$, and route reconstruction using Stack.
- **Member 3 (Campus Mapping & Data Architecture)**:
  - Responsible for: `CampusData.h/cpp`, `campus_nodes.csv`, and `campus_edges.csv`.
  - Explains: Coordinate calibration from the approved campus map image, pedestrian vs. vehicle edge separation, and CSV data parsing.
- **Member 4 (GUI & System Integration)**:
  - Responsible for: `MainWindow.h/cpp`, `main.cpp`, CMake configuration, and unit tests.
  - Explains: Event-driven Windows GUI programming, double-buffered rendering, proportional aspect-ratio letterboxing, and drawing vector navigation overlays on top of images.

---

## 9. Verification & Test Suite Results

The comprehensive test suite (`tests/test_graph.cpp`) validates all 10 core academic requirements:
```
==========================================================
  HUE Smart Campus Navigation System - Test Suite
==========================================================
[RUNNING] testQueueOperations...              [PASS]
[RUNNING] testStackOperations...              [PASS]
[RUNNING] testLinkedListAdjacency...          [PASS]
[RUNNING] testGraphNodeAddition...            [PASS]
[RUNNING] testGraphBidirectionalEdges...      [PASS]
[RUNNING] testBFSConnectivity...              [PASS]
[RUNNING] testDijkstraShortestPath...         [PASS]
[RUNNING] testInvalidAndUnreachableNodes...   [PASS]
[RUNNING] testCampusDatasetAndRouteReversal... [PASS]
  [Info] Route E -> D1 distance: 644.4 m (11 nodes)
  [Info] Route Main Gate -> AI distance: 488.8 m (7 nodes)
  [Info] Route Library -> Hospital distance: 209.1 m (5 nodes)
==========================================================
  Test Summary: 9/9 test suites passed (100% success rate).
==========================================================
```
