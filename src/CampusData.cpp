#include "../include/CampusData.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::string CampusData::resolveFilePath(const std::string& relativePath) {
    // List of candidate base paths
    std::vector<std::string> searchPaths = {
        relativePath,
        "../" + relativePath,
        "../../" + relativePath,
        "./data/" + relativePath,
        "../data/" + relativePath,
        "SmartCampusNavigation/" + relativePath
    };

    for (const auto& path : searchPaths) {
        std::ifstream test(path);
        if (test.good()) {
            return path;
        }
    }
    return relativePath; // Fallback to original
}

bool CampusData::loadCampus(Graph& graph, const std::string& nodesFilePath, const std::string& edgesFilePath) {
    std::string resolvedNodes = resolveFilePath(nodesFilePath);
    std::string resolvedEdges = resolveFilePath(edgesFilePath);

    // 1. Load Nodes
    std::ifstream nodesFile(resolvedNodes);
    if (!nodesFile.is_open()) {
        std::cerr << "[CampusData Error] Failed to open nodes CSV: " << resolvedNodes << std::endl;
        return false;
    }

    std::string line;
    bool isHeader = true;
    while (std::getline(nodesFile, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(ss, token, ',')) {
            parts.push_back(trim(token));
        }

        if (parts.size() >= 7) {
            int id = std::stoi(parts[0]);
            std::string code = parts[1];
            std::string nameEn = parts[2];
            std::string nameAr = parts[3];
            double x = std::stod(parts[4]);
            double y = std::stod(parts[5]);
            std::string type = parts[6];

            graph.addNode(id, code, nameEn, nameAr, x, y, type);
        }
    }
    nodesFile.close();

    // 2. Load Edges
    std::ifstream edgesFile(resolvedEdges);
    if (!edgesFile.is_open()) {
        std::cerr << "[CampusData Error] Failed to open edges CSV: " << resolvedEdges << std::endl;
        return false;
    }

    isHeader = true;
    while (std::getline(edgesFile, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(ss, token, ',')) {
            parts.push_back(trim(token));
        }

        if (parts.size() >= 3) {
            int from = std::stoi(parts[0]);
            int to = std::stoi(parts[1]);
            double distance = std::stod(parts[2]);
            // Every pedestrian walkway is bidirectional
            graph.addEdge(from, to, distance, true);
        }
    }
    edgesFile.close();

    std::cout << "[CampusData] Loaded " << graph.getNumVertices() << " nodes into graph." << std::endl;
    return true;
}

std::vector<int> CampusData::getSelectableLocations(const Graph& graph) {
    std::vector<int> locations;
    for (int i = 0; i < graph.getCapacity(); ++i) {
        if (graph.isValidNode(i)) {
            const NodeInfo& info = graph.getNodeInfo(i);
            // Include buildings, gates, squares, cafeterias, and key nodes
            if (info.type == "Building" || info.type == "Gate" ||
                info.type == "Square" || info.type == "Cafeteria" ||
                info.type == "SportsArea" || info.type == "BuildingAccess") {
                locations.push_back(i);
            }
        }
    }
    return locations;
}
