#include <string>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include "../include/Graph.h"
#include "../include/Dijkstra.h"

// Static persistent campus graph instance for WebAssembly runtime
static Graph* g_wasmGraph = nullptr;

static std::string trimStr(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

extern "C" {

/**
 * @brief Initializes the C++ Campus Graph from CSV strings inside WebAssembly.
 */
int initCampusFromData(const char* nodesCsv, const char* edgesCsv) {
    if (g_wasmGraph != nullptr) {
        delete g_wasmGraph;
    }
    g_wasmGraph = new Graph(120);

    // Parse Nodes CSV
    std::stringstream ssNodes(nodesCsv);
    std::string line;
    bool isHeader = true;
    while (std::getline(ssNodes, line)) {
        line = trimStr(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) { isHeader = false; continue; }

        std::stringstream ssLine(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(ssLine, token, ',')) {
            parts.push_back(trimStr(token));
        }

        if (parts.size() >= 7) {
            int id = std::stoi(parts[0]);
            std::string code = parts[1];
            std::string nameEn = parts[2];
            std::string nameAr = parts[3];
            double x = std::stod(parts[4]);
            double y = std::stod(parts[5]);
            std::string type = parts[6];

            g_wasmGraph->addNode(id, code, nameEn, nameAr, x, y, type);
        }
    }

    // Parse Edges CSV
    std::stringstream ssEdges(edgesCsv);
    isHeader = true;
    while (std::getline(ssEdges, line)) {
        line = trimStr(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) { isHeader = false; continue; }

        std::stringstream ssLine(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(ssLine, token, ',')) {
            parts.push_back(trimStr(token));
        }

        if (parts.size() >= 3) {
            int from = std::stoi(parts[0]);
            int to = std::stoi(parts[1]);
            double distance = std::stod(parts[2]);
            g_wasmGraph->addEdge(from, to, distance, true);
        }
    }

    return g_wasmGraph->getNumVertices();
}

/**
 * @brief Computes shortest pedestrian path using C++ Dijkstra without heaps.
 * Returns a JSON string that the web frontend consumes.
 */
char* calculateRouteWasm(int startId, int destId) {
    if (g_wasmGraph == nullptr) {
        const char* err = "{\"found\":false,\"error\":\"Graph not initialized\"}";
        char* out = (char*)malloc(strlen(err) + 1);
        strcpy(out, err);
        return out;
    }

    RouteResult result = Dijkstra::findShortestPath(*g_wasmGraph, startId, destId);

    std::ostringstream json;
    json << std::fixed << std::setprecision(1);
    json << "{";
    json << "\"found\":" << (result.found ? "true" : "false") << ",";
    json << "\"totalDistance\":" << result.totalDistance << ",";
    json << "\"engine\":\"C++ WebAssembly (Custom LinkedList + Dijkstra O(V^2))\",";

    // Path IDs
    json << "\"path\":[";
    for (size_t i = 0; i < result.pathNodeIds.size(); ++i) {
        if (i > 0) json << ",";
        json << result.pathNodeIds[i];
    }
    json << "],";

    // Instructions
    json << "\"instructions\":[";
    for (size_t i = 0; i < result.instructions.size(); ++i) {
        if (i > 0) json << ",";
        // Escape quotes
        std::string s = result.instructions[i];
        std::string escaped = "";
        for (char c : s) {
            if (c == '"') escaped += "\\\"";
            else escaped += c;
        }
        json << "\"" << escaped << "\"";
    }
    json << "]";
    json << "}";

    std::string str = json.str();
    char* out = (char*)malloc(str.size() + 1);
    strcpy(out, str.c_str());
    return out;
}

/**
 * @brief Frees allocated JSON strings in WebAssembly heap.
 */
void freeString(char* ptr) {
    if (ptr != nullptr) {
        free(ptr);
    }
}

} // extern "C"
