#include "../include/Dijkstra.h"
#include <sstream>
#include <iomanip>

RouteResult Dijkstra::findShortestPath(const Graph& graph, int startNode, int destNode) {
    RouteResult result;

    if (!graph.isValidNode(startNode) || !graph.isValidNode(destNode)) {
        return result;
    }

    int n = graph.getCapacity();

    // Dynamically allocated arrays for classical O(V^2) Dijkstra (no heap/priority_queue)
    double* dist = new double[n];
    bool* visited = new bool[n];
    int* parent = new int[n];

    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[startNode] = 0.0;

    for (int step = 0; step < n; ++step) {
        // Step 1: Linear minimum search among unvisited vertices
        double minDist = INF;
        int u = -1;

        for (int v = 0; v < n; ++v) {
            if (graph.isValidNode(v) && !visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        // If no reachable unvisited node remains or target reached
        if (u == -1 || minDist == INF) {
            break;
        }

        visited[u] = true;

        if (u == destNode) {
            break;
        }

        // Step 2: Relax edges using custom linked-list adjacency list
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

    // Check if destination is reachable
    if (dist[destNode] == INF) {
        delete[] dist;
        delete[] visited;
        delete[] parent;
        return result; // result.found remains false
    }

    result.found = true;
    result.totalDistance = dist[destNode];

    // Step 3: Reconstruct path using custom linked-list Stack
    Stack pathStack;
    int curr = destNode;
    while (curr != -1) {
        pathStack.push(curr);
        if (curr == startNode) {
            break;
        }
        curr = parent[curr];
    }

    // Pop from stack to assemble chronological path
    while (!pathStack.isEmpty()) {
        int nodeId = pathStack.pop();
        result.pathNodeIds.push_back(nodeId);
        const NodeInfo& info = graph.getNodeInfo(nodeId);
        result.pathNodeCodes.push_back(info.code);
        result.pathNodeNamesEn.push_back(info.nameEn);
        result.pathNodeNamesAr.push_back(info.nameAr);
    }

    // Step 4: Generate turn-by-turn navigation instructions
    if (!result.pathNodeIds.empty()) {
        const NodeInfo& startInfo = graph.getNodeInfo(startNode);
        result.instructions.push_back("Start at: " + startInfo.nameEn + " (" + startInfo.code + ")");

        for (size_t i = 0; i + 1 < result.pathNodeIds.size(); ++i) {
            int fromId = result.pathNodeIds[i];
            int toId = result.pathNodeIds[i + 1];
            double edgeDist = graph.getEdgeDistance(fromId, toId);

            const NodeInfo& toInfo = graph.getNodeInfo(toId);
            std::ostringstream ss;
            ss << std::fixed << std::setprecision(1);

            if (toInfo.type == "Square") {
                ss << "Cross " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else if (toInfo.type == "Building") {
                ss << "Walk to " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else if (toInfo.type == "Gate") {
                ss << "Pass through " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            } else {
                ss << "Proceed along walkway to " << toInfo.nameEn << " (" << toInfo.code << ") - " << edgeDist << " m";
            }
            result.instructions.push_back(ss.str());
        }

        const NodeInfo& destInfo = graph.getNodeInfo(destNode);
        result.instructions.push_back("Arrive at destination: " + destInfo.nameEn + " (" + destInfo.code + ")");
    }

    delete[] dist;
    delete[] visited;
    delete[] parent;

    return result;
}
