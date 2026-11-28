#include "../include/CampusData.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Helper function to remove leading and trailing spaces
static string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Find files in current or parent folders
string CampusData::resolveFilePath(const string& relativePath) {
    vector<string> searchPaths = {
        relativePath,
        "../" + relativePath,
        "../../" + relativePath,
        "./data/" + relativePath,
        "../data/" + relativePath,
        "SmartCampusNavigation/" + relativePath
    };

    for (const auto& path : searchPaths) {
        ifstream test(path);
        if (test.good()) {
            return path;
        }
    }
    return relativePath;
}

// Load campus nodes and edges from external CSV files into the Graph
bool CampusData::loadCampus(Graph& graph, const string& nodesFilePath, const string& edgesFilePath) {
    string resolvedNodes = resolveFilePath(nodesFilePath);
    string resolvedEdges = resolveFilePath(edgesFilePath);

    // 1. Read Nodes CSV
    ifstream nodesFile(resolvedNodes);
    if (!nodesFile.is_open()) {
        cerr << "[Error] Could not open nodes CSV file: " << resolvedNodes << endl;
        return false;
    }

    string line;
    bool isHeader = true;
    while (getline(nodesFile, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> parts;
        while (getline(ss, token, ',')) {
            parts.push_back(trim(token));
        }

        if (parts.size() >= 7) {
            int id = stoi(parts[0]);
            string code = parts[1];
            string nameEn = parts[2];
            string nameAr = parts[3];
            double x = stod(parts[4]);
            double y = stod(parts[5]);
            string type = parts[6];

            graph.addNode(id, code, nameEn, nameAr, x, y, type);
        }
    }
    nodesFile.close();

    // 2. Read Edges CSV
    ifstream edgesFile(resolvedEdges);
    if (!edgesFile.is_open()) {
        cerr << "[Error] Could not open edges CSV file: " << resolvedEdges << endl;
        return false;
    }

    isHeader = true;
    while (getline(edgesFile, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }

        stringstream ss(line);
        string token;
        vector<string> parts;
        while (getline(ss, token, ',')) {
            parts.push_back(trim(token));
        }

        if (parts.size() >= 3) {
            int from = stoi(parts[0]);
            int to = stoi(parts[1]);
            double distance = stod(parts[2]);
            // Walkways are bidirectional
            graph.addEdge(from, to, distance, true);
        }
    }
    edgesFile.close();

    cout << "[CampusData] Loaded " << graph.getNumVertices() << " campus nodes into Graph." << endl;
    return true;
}

// Return list of selectable destinations for dropdowns and click selection
vector<int> CampusData::getSelectableLocations(const Graph& graph) {
    vector<int> locations;
    for (int i = 0; i < graph.getCapacity(); i++) {
        if (graph.isValidNode(i)) {
            const NodeInfo& info = graph.getNodeInfo(i);
            if (info.type == "Building" || info.type == "Gate" ||
                info.type == "Square" || info.type == "Cafeteria" ||
                info.type == "SportsArea" || info.type == "BuildingAccess") {
                locations.push_back(i);
            }
        }
    }
    return locations;
}
