#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <queue>
#include <vector>
#include <unordered_map>

using namespace std;

class Graph{
    private:
        unordered_map<string, vector<string>> adjList;

    public:
        void addVertex(string v);
        void addEdge(string buildA, string buildB);
        void printGraph();
        void degreeCount();
        void loadGraph(string vfilename, string efilename);

        void bfsReachable(string start);
        void bfsShortestPath(string start, string end);

        void connectivityReport();

        //for member a loadfile argument
        vector<string> getBuildingNames();

};

#endif
