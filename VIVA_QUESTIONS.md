# Viva & Defense Questions – Smart Campus Navigation System
**Horus University in Egypt (HUE) – Data Structures & Algorithms**

This document prepares our 4-person team for questions the doctor or examination committee might ask during the project defense. Every answer is direct, technically sound, and explained in clear, simple terms.

---

## Category 1: Fundamental Data Structures & Pointers

### Q1: What is a pointer, and where did you use pointers in this project?
**Answer:**
A pointer is a variable that stores the memory address of another variable or object.
In our project, pointers are used in four key places:
1. In `EdgeNode* next` inside our custom **Linked List** to link each neighboring edge to the next.
2. In `QueueNode* next`, `frontNode`, and `rearNode` inside our custom **Queue** to manage the FIFO order.
3. In `StackNode* next` and `topNode` inside our custom **Stack** to manage the LIFO order.
4. In `LinkedList* adjList` and `NodeInfo* nodes` inside the **Graph** to dynamically allocate arrays sized according to campus capacity on the heap.

---

### Q2: Why did you implement a custom Linked List instead of using `std::vector` for the Adjacency List?
**Answer:**
1. **Curriculum Objective**: Our course focuses on understanding dynamic memory allocation, pointer manipulation, and implementing core data structures from scratch.
2. **Efficiency**: A linked list allows $O(1)$ constant-time insertion of new edges at the head of the list without needing memory reallocations or dynamic resizing like a vector.
3. **Memory Economy**: Each vertex only allocates memory for the exact number of edges it actually has.

---

### Q3: How do you prevent memory leaks when deleting linked-list nodes?
**Answer:**
We implement a destructor (`~LinkedList()`) that calls our `clear()` method. In `clear()`, we traverse the list using a temporary pointer:
```cpp
void LinkedList::clear() {
    EdgeNode* curr = head;
    while (curr != nullptr) {
        EdgeNode* nextNode = curr->next; // Save pointer to next node first!
        delete curr;                     // Delete current node
        curr = nextNode;                 // Move to saved next node
    }
    head = nullptr;
    count = 0;
}
```
If we deleted `curr` before saving `curr->next`, we would lose the address of the rest of the list, causing a memory leak or dangling pointer crash.

---

### Q4: What is the Rule of Three, and how did you apply it?
**Answer:**
In C++, if a class manages dynamic heap memory (using `new`), it must define three special member functions:
1. **Destructor** (to free memory with `delete`).
2. **Copy Constructor** (to perform a deep copy rather than copying raw pointer addresses).
3. **Copy Assignment Operator (`operator=`)** (to safely deallocate existing memory and deep-copy from another instance).
We implemented all three for `LinkedList`, `Queue`, and `Stack`.

---

## Category 2: Queue, Stack, and Graph Representation

### Q5: How is the campus represented as a Graph?
**Answer:**
The campus is represented as a weighted, undirected graph $G = (V, E)$:
- **Vertices ($V$)**: Represent physical campus locations (64 locations: faculties, gates, central squares, cafeterias, and pedestrian intersections).
- **Edges ($E$)**: Represent physical pedestrian walkways connecting pairs of locations.
- **Edge Weights**: Represent the real walking distance in meters between two connected points.

---

### Q6: What is an Adjacency List, and how does your Graph store it?
**Answer:**
An Adjacency List is an array where each index $i$ represents a vertex, and the value at that index is a list of all vertices directly connected to vertex $i$.
In our `Graph` class:
```cpp
LinkedList* adjList; // Dynamically allocated array of LinkedLists
```
Vertex $u$ has an adjacency list `adjList[u]`. To visit all neighbors of vertex $u$, we start at `adjList[u].getHead()` and follow the `->next` pointers.

---

### Q7: How does your custom Queue work, and where is it used?
**Answer:**
Our `Queue` is a FIFO (First-In, First-Out) data structure implemented with a linked list. We maintain two pointers:
- `frontNode`: Where elements are removed (`dequeue()`).
- `rearNode`: Where new elements are appended (`enqueue()`).
Both `enqueue` and `dequeue` operate in $O(1)$ constant time.
We use the Queue in `Graph::isConnectedBFS()` to perform Breadth-First Search and verify that a path exists between two campus locations.

---

### Q8: How does your custom Stack work, and why is it needed in Dijkstra?
**Answer:**
Our `Stack` is a LIFO (Last-In, First-Out) data structure with a `topNode` pointer. Pushing and popping operate in $O(1)$ constant time.
**Why we need it in Dijkstra**:
When Dijkstra calculates the shortest path, we store the predecessor of each vertex in an array `parent[]`. To find the route, we backtrack starting from the **Destination**:
$$\text{Destination} \to \text{Predecessor } 1 \to \text{Predecessor } 2 \to \dots \to \text{Start}$$
Because this backtracking produces the path in **reverse order**, we push each node onto our `Stack` and then pop them off. Since a Stack reverses order, popping yields the route in **correct chronological order**:
$$\text{Start} \to \text{Predecessor } 2 \to \text{Predecessor } 1 \to \text{Destination}$$

---

## Category 3: Dijkstra Algorithm & Complexity

### Q9: Why did you NOT use a Heap or `std::priority_queue` in Dijkstra?
**Answer:**
**By course requirement**: Binary heaps and priority queues have not been covered yet in our Data Structures syllabus.
Therefore, we implemented classical Dijkstra using:
- A `dist[]` array to track shortest known distances.
- A `visited[]` boolean array.
- A **linear search loop** across all unvisited vertices to select the vertex with minimum distance.

---

### Q10: How does linear minimum selection work in your Dijkstra implementation?
**Answer:**
In each iteration of Dijkstra, we find the unvisited node with the smallest distance using a simple loop:
```cpp
double minDist = INF;
int u = -1;
for (int v = 0; v < n; v++) {
    if (graph.isValidNode(v) && !visited[v] && dist[v] < minDist) {
        minDist = dist[v];
        u = v;
    }
}
```
This loop checks each vertex in $O(V)$ time. Since it runs at most $V$ times, the overall minimum selection takes $O(V^2)$ time.

---

### Q11: What is the Time and Space Complexity of your Dijkstra implementation?
**Answer:**
- **Time Complexity**:
  - Finding minimum distance vertex: $V \times O(V) = O(V^2)$.
  - Relaxing edges across all adjacency lists: each edge is checked once, which is $O(E)$.
  - **Total Time Complexity**: $\mathcal{O}(V^2 + E)$.
  - For our university campus where $|V| = 64$ and $|E| \approx 80$, $V^2 \approx 4096$ operations, which executes in **less than 0.05 milliseconds** on any modern processor!
- **Space Complexity**:
  - `dist[]`, `visited[]`, `parent[]` arrays: $3 \times O(V) = O(V)$.
  - Stack for path reconstruction: at most $O(V)$.
  - **Total Space Complexity**: $\mathcal{O}(V + E)$ auxiliary memory.

---

### Q12: What does "Edge Relaxation" mean in Dijkstra?
**Answer:**
Edge relaxation is the process of checking whether walking through a vertex $u$ provides a shorter path to its neighbor $v$ than the current known distance `dist[v]`:
```cpp
if (dist[u] + weight < dist[v]) {
    dist[v] = dist[u] + weight;
    parent[v] = u; // Update best path to v
}
```
If traveling through $u$ is shorter, we update `dist[v]` and record $u$ as the parent of $v$.

---

## Category 4: Edge Cases & Real-World Validation

### Q13: What happens if the user selects the same location as both Start and Destination?
**Answer:**
Our system handles this immediately as an edge case:
- It returns `totalDistance = 0.0 m`.
- The path contains just that single node.
- It displays a friendly instruction: *"You are already at your destination: [Location Name] (0.0 m)"*.
- It does not run unnecessary graph loops.

---

### Q14: How does the system handle an unreachable destination?
**Answer:**
If no pedestrian path connects the start and destination:
- After Dijkstra completes, `dist[destNode]` remains equal to `INF` ($\infty$).
- The algorithm detects this, deallocates its temporary arrays, and returns `result.found = false`.
- The user interface displays: *"No pedestrian route found between selected points."*

---

### Q15: Why are pedestrian paths bidirectional?
**Answer:**
On campus, students can walk in both directions along any walkway. Therefore, when an edge $(u, v)$ is added with distance $d$, we insert $v$ into the adjacency list of $u$, and we also insert $u$ into the adjacency list of $v$.
This guarantees path symmetry: distance from Faculty of Engineering ($E$) to Dentistry 1 ($D1$) is exactly the same as $D1 \to E$ ($644.4\text{ m}$).

---

### Q16: Why are vehicle roads (red paths) excluded from pedestrian navigation?
**Answer:**
**Safety and campus regulations**: Horus University campus map explicitly distinguishes red paths for vehicular traffic and purple paths for pedestrians. Pedestrians must not walk along vehicle roadways unless an authorized pedestrian crossing exists. Our graph strictly models pedestrian walkways and central plazas/squares.

---

## Category 5: Architecture, Map Integration & Deployment

### Q17: How is the visual campus map linked to the Graph coordinates?
**Answer:**
1. The approved campus map is a $1448 \times 1086$ pixel PNG image.
2. In `data/campus_nodes.csv`, each node stores its $(X, Y)$ pixel coordinates on this original image.
3. When rendering in the desktop GUI or web canvas:
   - The map image is scaled to fit the window while preserving its aspect ratio.
   - A transformation converts world map coordinates $(X, Y)$ into screen coordinates $(X_{screen}, Y_{screen})$ using `offsetX + X * scale`.
   - The route line is drawn as a vector overlay on top of the map image using these transformed coordinates without altering the original image file!

---

### Q18: How does the web version work, and what is WebAssembly?
**Answer:**
- **Web Version**: A responsive web application accessible on phones, tablets, and desktops with smooth pinch-to-zoom and pan.
- **WebAssembly (WASM)**: A binary code format that allows C++ code to run inside web browsers at near-native speed.
- In our GitHub Actions pipeline, the Emscripten compiler compiles our exact C++ data structures (`LinkedList.cpp`, `Queue.cpp`, `Stack.cpp`, `Graph.cpp`, `Dijkstra.cpp`, and `wasm_bindings.cpp`) into `hue_nav.wasm`.
- The browser loads this module and executes the compiled C++ Dijkstra algorithm directly inside the web browser!

---

## 4-Student Team Presentation Checklist

| Student | Topic to Present | Practice Answering |
|---|---|---|
| **Member 1** | Pointers & Linked List | Q1, Q2, Q3, Q4 |
| **Member 2** | Graph, Queue & Stack | Q5, Q6, Q7, Q8 |
| **Member 3** | Dijkstra & Complexity | Q9, Q10, Q11, Q12 |
| **Member 4** | Map Coordinates, Edge Cases & UI | Q13, Q14, Q15, Q16, Q17, Q18 |
