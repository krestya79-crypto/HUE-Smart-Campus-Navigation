#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include <string>
#include <limits>
#include "Graph.h"
#include "Stack.h"

/**
 * @brief Encapsulates the shortest path navigation result.
 */
struct RouteResult {
    bool found;
    double totalDistance;
    std::vector<int> pathNodeIds;
    std::vector<std::string> pathNodeCodes;
    std::vector<std::string> pathNodeNamesEn;
    std::vector<std::string> pathNodeNamesAr;
    std::vector<std::string> instructions;

    RouteResult() : found(false), totalDistance(0.0) {}
};

/**
 * @brief Classical Dijkstra Shortest Path implementation without Heaps or Priority Queues.
 * Uses array-based linear selection of the minimum distance vertex (O(V^2 + E) complexity).
 * Uses a custom linked-list Stack for path backtracking and reconstruction.
 */
class Dijkstra {
public:
    static constexpr double INF = std::numeric_limits<double>::infinity();

    /**
     * @brief Computes shortest pedestrian path between start and destination.
     * @param graph The campus navigation graph.
     * @param startNode ID of origin node.
     * @param destNode ID of destination node.
     * @return RouteResult containing distance, path sequence, and turn-by-turn guidance.
     */
    static RouteResult findShortestPath(const Graph& graph, int startNode, int destNode);
};

#endif // DIJKSTRA_H
