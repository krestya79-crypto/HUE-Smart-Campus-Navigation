#include <iostream>
#include <cassert>
#include <cmath>
#include <string>
#include <vector>
#include "../include/LinkedList.h"
#include "../include/Queue.h"
#include "../include/Stack.h"
#include "../include/Graph.h"
#include "../include/Dijkstra.h"
#include "../include/CampusData.h"

int testsPassed = 0;
int testsTotal = 0;

#define RUN_TEST(name) \
    do { \
        testsTotal++; \
        std::cout << "[RUNNING] " << #name << "..." << std::endl; \
        try { \
            name(); \
            testsPassed++; \
            std::cout << "  [PASS] " << #name << std::endl; \
        } catch (const std::exception& e) { \
            std::cout << "  [FAIL] " << #name << " - " << e.what() << std::endl; \
        } \
    } while (0)

void testQueueOperations() {
    Queue q;
    assert(q.isEmpty());
    assert(q.size() == 0);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    assert(!q.isEmpty());
    assert(q.size() == 3);
    assert(q.peek() == 10);

    assert(q.dequeue() == 10);
    assert(q.peek() == 20);
    assert(q.dequeue() == 20);
    assert(q.dequeue() == 30);

    assert(q.isEmpty());
    assert(q.size() == 0);

    // Test copy constructor and assignment
    q.enqueue(100);
    q.enqueue(200);
    Queue q2 = q;
    assert(q2.dequeue() == 100);
    assert(q2.dequeue() == 200);
    assert(q.size() == 2); // Original intact
}

void testStackOperations() {
    Stack s;
    assert(s.isEmpty());
    assert(s.size() == 0);

    s.push(1);
    s.push(2);
    s.push(3);

    assert(!s.isEmpty());
    assert(s.size() == 3);
    assert(s.peek() == 3);

    assert(s.pop() == 3);
    assert(s.pop() == 2);
    assert(s.pop() == 1);
    assert(s.isEmpty());

    // Test copy constructor and order preservation
    s.push(50);
    s.push(60);
    Stack s2 = s;
    assert(s2.pop() == 60);
    assert(s2.pop() == 50);
    assert(s.size() == 2);
}

void testLinkedListAdjacency() {
    LinkedList list;
    assert(list.isEmpty());

    list.insert(5, 42.5);
    list.insert(8, 19.2);

    assert(list.size() == 2);
    EdgeNode* e5 = list.find(5);
    assert(e5 != nullptr);
    assert(std::abs(e5->distance - 42.5) < 0.001);

    EdgeNode* e8 = list.find(8);
    assert(e8 != nullptr);
    assert(std::abs(e8->distance - 19.2) < 0.001);

    // Update weight
    list.insert(5, 55.0);
    assert(list.size() == 2);
    assert(std::abs(list.find(5)->distance - 55.0) < 0.001);

    // Remove
    assert(list.remove(5));
    assert(list.find(5) == nullptr);
    assert(list.size() == 1);
}

void testGraphNodeAddition() {
    Graph g(10);
    assert(g.addNode(0, "N0", "Gate North", "مدخل شمال", 100, 100, "Gate"));
    assert(g.addNode(1, "E", "Faculty of Engineering", "كلية الهندسة", 200, 200, "Building"));
    assert(!g.addNode(999, "INV", "Invalid", "غير صالح", 0, 0, "None")); // Out of bounds

    assert(g.getNumVertices() == 2);
    assert(g.isValidNode(0));
    assert(g.isValidNode(1));
    assert(!g.isValidNode(2));
}

void testGraphBidirectionalEdges() {
    Graph g(10);
    g.addNode(0, "A", "Node A", "أ", 0, 0, "Test");
    g.addNode(1, "B", "Node B", "ب", 10, 10, "Test");

    assert(g.addEdge(0, 1, 14.14, true));
    assert(std::abs(g.getEdgeDistance(0, 1) - 14.14) < 0.01);
    assert(std::abs(g.getEdgeDistance(1, 0) - 14.14) < 0.01); // Bidirectional check
}

void testBFSConnectivity() {
    Graph g(10);
    g.addNode(0, "A", "Node A", "أ", 0, 0, "Test");
    g.addNode(1, "B", "Node B", "ب", 1, 1, "Test");
    g.addNode(2, "C", "Node C", "ج", 2, 2, "Test");
    g.addNode(3, "D", "Node D", "د", 3, 3, "Test"); // Disconnected component

    g.addEdge(0, 1, 5.0);
    g.addEdge(1, 2, 7.0);

    assert(g.isConnectedBFS(0, 2));
    assert(g.isConnectedBFS(2, 0)); // Bidirectional
    assert(!g.isConnectedBFS(0, 3)); // Disconnected
}

void testDijkstraShortestPath() {
    Graph g(10);
    g.addNode(0, "A", "Node A", "أ", 0, 0, "Test");
    g.addNode(1, "B", "Node B", "ب", 1, 1, "Test");
    g.addNode(2, "C", "Node C", "ج", 2, 2, "Test");

    // Path 1: 0 -> 2 direct with distance 10
    g.addEdge(0, 2, 10.0);
    // Path 2: 0 -> 1 -> 2 with distance 3 + 4 = 7 (shorter!)
    g.addEdge(0, 1, 3.0);
    g.addEdge(1, 2, 4.0);

    RouteResult res = Dijkstra::findShortestPath(g, 0, 2);
    assert(res.found);
    assert(std::abs(res.totalDistance - 7.0) < 0.001);
    assert(res.pathNodeIds.size() == 3);
    assert(res.pathNodeIds[0] == 0);
    assert(res.pathNodeIds[1] == 1);
    assert(res.pathNodeIds[2] == 2);
}

void testInvalidAndUnreachableNodes() {
    Graph g(10);
    g.addNode(0, "A", "Node A", "أ", 0, 0, "Test");
    g.addNode(1, "B", "Node B", "ب", 1, 1, "Test");
    // No edge between 0 and 1

    // Unreachable destination
    RouteResult resUnreachable = Dijkstra::findShortestPath(g, 0, 1);
    assert(!resUnreachable.found);
    assert(resUnreachable.pathNodeIds.empty());

    // Invalid node IDs
    RouteResult resInvalid = Dijkstra::findShortestPath(g, -1, 5);
    assert(!resInvalid.found);
}

void testCampusDatasetAndRouteReversal() {
    Graph campusGraph(100);
    bool loaded = CampusData::loadCampus(campusGraph, "data/campus_nodes.csv", "data/campus_edges.csv");
    assert(loaded);
    assert(campusGraph.getNumVertices() >= 38);

    // Find E (Faculty of Engineering) and D1 (Faculty of Dentistry 1)
    int nodeE = campusGraph.findNodeByCode("E");
    int nodeD1 = campusGraph.findNodeByCode("D1");

    assert(nodeE != -1);
    assert(nodeD1 != -1);

    // Forward route: E -> D1 (as in the university example!)
    RouteResult routeForward = Dijkstra::findShortestPath(campusGraph, nodeE, nodeD1);
    assert(routeForward.found);
    assert(routeForward.totalDistance > 0);
    assert(!routeForward.pathNodeIds.empty());
    assert(routeForward.pathNodeIds.front() == nodeE);
    assert(routeForward.pathNodeIds.back() == nodeD1);

    // Reverse route: D1 -> E
    RouteResult routeReverse = Dijkstra::findShortestPath(campusGraph, nodeD1, nodeE);
    assert(routeReverse.found);
    assert(std::abs(routeForward.totalDistance - routeReverse.totalDistance) < 0.001);
    assert(routeReverse.pathNodeIds.front() == nodeD1);
    assert(routeReverse.pathNodeIds.back() == nodeE);

    // Route passes through squares or pedestrian walkways
    bool passesThroughSquaresOrWalkways = false;
    for (int id : routeForward.pathNodeIds) {
        std::string type = campusGraph.getNodeInfo(id).type;
        if (type == "Square" || type == "Intersection" || type == "BuildingAccess") {
            passesThroughSquaresOrWalkways = true;
            break;
        }
    }
    assert(passesThroughSquaresOrWalkways);

    // Test another route: Main Gate to Artificial Intelligence (A)
    int nodeGate = campusGraph.findNodeByCode("GATE_MAIN");
    int nodeAI = campusGraph.findNodeByCode("A");
    assert(nodeGate != -1 && nodeAI != -1);

    RouteResult routeGateToAI = Dijkstra::findShortestPath(campusGraph, nodeGate, nodeAI);
    assert(routeGateToAI.found);
    assert(routeGateToAI.totalDistance > 0);

    // Test Library (LIB) to Hospital (M3)
    int nodeLIB = campusGraph.findNodeByCode("LIB");
    int nodeM3 = campusGraph.findNodeByCode("M3");
    assert(nodeLIB != -1 && nodeM3 != -1);

    RouteResult routeLibToM3 = Dijkstra::findShortestPath(campusGraph, nodeLIB, nodeM3);
    assert(routeLibToM3.found);
    assert(routeLibToM3.totalDistance > 0);

    std::cout << "  [Info] Route E -> D1 distance: " << routeForward.totalDistance << " m ("
              << routeForward.pathNodeIds.size() << " nodes)" << std::endl;
    std::cout << "  [Info] Route Main Gate -> AI distance: " << routeGateToAI.totalDistance << " m ("
              << routeGateToAI.pathNodeIds.size() << " nodes)" << std::endl;
    std::cout << "  [Info] Route Library -> Hospital distance: " << routeLibToM3.totalDistance << " m ("
              << routeLibToM3.pathNodeIds.size() << " nodes)" << std::endl;
}

int main() {
    std::cout << "==========================================================" << std::endl;
    std::cout << "  HUE Smart Campus Navigation System - Test Suite" << std::endl;
    std::cout << "==========================================================" << std::endl;

    RUN_TEST(testQueueOperations);
    RUN_TEST(testStackOperations);
    RUN_TEST(testLinkedListAdjacency);
    RUN_TEST(testGraphNodeAddition);
    RUN_TEST(testGraphBidirectionalEdges);
    RUN_TEST(testBFSConnectivity);
    RUN_TEST(testDijkstraShortestPath);
    RUN_TEST(testInvalidAndUnreachableNodes);
    RUN_TEST(testCampusDatasetAndRouteReversal);

    std::cout << "==========================================================" << std::endl;
    std::cout << "  Test Summary: " << testsPassed << "/" << testsTotal << " passed." << std::endl;
    std::cout << "==========================================================" << std::endl;

    return (testsPassed == testsTotal) ? 0 : 1;
}
