#ifndef CAMPUS_DATA_H
#define CAMPUS_DATA_H

#include <string>
#include <vector>
#include "Graph.h"

/**
 * @brief Helper to load campus nodes and edges from external CSV files.
 * Provides fallback searching and structured access for the GUI.
 */
class CampusData {
public:
    static bool loadCampus(Graph& graph,
                           const std::string& nodesFilePath = "data/campus_nodes.csv",
                           const std::string& edgesFilePath = "data/campus_edges.csv");

    static std::string resolveFilePath(const std::string& relativePath);

    static std::vector<int> getSelectableLocations(const Graph& graph);
};

#endif // CAMPUS_DATA_H
