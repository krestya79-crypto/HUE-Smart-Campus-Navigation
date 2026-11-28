#include "../include/Dijkstra.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

RouteResult Dijkstra::findShortestPath(const Graph& graph, int startNode, int destNode) {
    RouteResult result;

    // Validate node IDs
    if (!graph.isValidNode(startNode) || !graph.isValidNode(destNode)) {
        return result;
    }

    // Special Case: Starting point and Destination are identical
    if (startNode == destNode) {
        const NodeInfo& info = graph.getNodeInfo(startNode);
        result.found = true;
        result.totalDistance = 0.0;
        result.pathNodeIds.push_back(startNode);
        result.pathNodeCodes.push_back(info.code);
        result.pathNodeNamesEn.push_back(info.nameEn);
        result.pathNodeNamesAr.push_back(info.nameAr);
        result.instructions.push_back("You are already at your destination: " + info.nameEn + " (" + info.code + ")");
        return result;
    }

    int n = graph.getCapacity();

    // Step 1: Allocate standard arrays for Dijkstra without Heap or Priority Queue
    double* dist = new double[n];
    bool* visited = new bool[n];
    int* parent = new int[n];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[startNode] = 0.0;

    // Step 2: Main Dijkstra loop (executes at most n times)
    for (int step = 0; step < n; step++) {
        // Linear minimum distance selection (O(V) per iteration)
        double minDist = INF;
        int u = -1;

        for (int v = 0; v < n; v++) {
            if (graph.isValidNode(v) && !visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        // If no reachable unvisited node remains
        if (u == -1 || minDist == INF) {
            break;
        }

        visited[u] = true;

        // If we reached the destination, we can finish early
        if (u == destNode) {
            break;
        }

        // Relax all outgoing edges using our custom linked list
        EdgeNode* edge = graph.getNeighbors(u);
        while (edge != nullptr) {
            int v = edge->destination;
            double weight = edge->distance;

            if (graph.isValidNode(v) && !visited[v]) {
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                }
            }
            edge = edge->next;
        }
    }

    // Check if the destination is unreachable
    if (dist[destNode] == INF) {
        delete[] dist;
        delete[] visited;
        delete[] parent;
        return result; // result.found is false
    }

    result.found = true;
    result.totalDistance = dist[destNode];

    // Step 3: Reconstruct path using our custom linked-list Stack
    Stack pathStack;
    int curr = destNode;
    while (curr != -1) {
        pathStack.push(curr);
        if (curr == startNode) {
            break;
        }
        curr = parent[curr];
    }

    // Pop from stack to assemble path in forward chronological order
    while (!pathStack.isEmpty()) {
        int nodeId = pathStack.pop();
        result.pathNodeIds.push_back(nodeId);
        const NodeInfo& info = graph.getNodeInfo(nodeId);
        result.pathNodeCodes.push_back(info.code);
        result.pathNodeNamesEn.push_back(info.nameEn);
        result.pathNodeNamesAr.push_back(info.nameAr);
    }

    // Step 4: Generate readable turn-by-turn navigation instructions
    if (!result.pathNodeIds.empty()) {
        const NodeInfo& startInfo = graph.getNodeInfo(startNode);
        result.instructions.push_back("Start at: " + startInfo.nameEn + " (" + startInfo.code + ")");

        for (size_t i = 0; i + 1 < result.pathNodeIds.size(); i++) {
            int fromId = result.pathNodeIds[i];
            int toId = result.pathNodeIds[i + 1];
            double edgeDist = graph.getEdgeDistance(fromId, toId);

            const NodeInfo& toInfo = graph.getNodeInfo(toId);
            ostringstream ss;
            ss << fixed << setprecision(1);

            if (toInfo.type == "Square") {
                ss << "Cross " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else if (toInfo.type == "Building") {
                ss << "Walk to " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else if (toInfo.type == "Gate") {
                ss << "Pass through " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else {
                ss << "Walk along walkway to " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            }
            result.instructions.push_back(ss.str());
        }

        const NodeInfo& destInfo = graph.getNodeInfo(destNode);
        result.instructions.push_back("Arrive at destination: " + destInfo.nameEn + " (" + destInfo.code + ")");
    }

    // Free allocated arrays
    delete[] dist;
    delete[] visited;
    delete[] parent;

    return result;
}
