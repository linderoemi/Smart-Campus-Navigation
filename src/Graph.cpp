#include "Graph.h"

#include <vector>
#include <iostream>
#include <queue>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

void Graph::addVertex(string v){
    if (adjList.find(v) == adjList.end()){
        adjList[v];
    }
}

void Graph::addEdge(string buildA, string buildB){
    adjList[buildA].push_back(buildB);
    adjList[buildB].push_back(buildA);
}

void Graph::printGraph(){
    if (adjList.empty()){
        cout << "Empty files given." << endl;
    }

    for (const auto& [node, neighbors] : adjList){
        cout << node << "|";
        if (neighbors.empty()){
            cout << "None";
        }
        else{
            for(const auto& neighbor : neighbors){
                cout << neighbor << ", ";
            }
        }
        cout << endl;
    }
}

void Graph::degreeCount(){
    if (adjList.empty()){
        cout << "Empty files given." << endl;
        return;
    }
    
    int totalConnections = 0;
    for (const auto& [node, neighbors] : adjList){
        int count = neighbors.size();
        totalConnections += count;
        cout << node << "|" << count << endl;
    }
    cout << "Total buildings:" << adjList.size() << " ";
    cout << "Total connections:" << totalConnections / 2 << endl;
}

void Graph::loadGraph(string vfilename, string efilename){
    ifstream vfile(vfilename);
    if (!vfile.is_open()){
        cout << "This file is empty." << endl;
    } else{
        string ignore_line;
        getline(vfile, ignore_line);
        cout << "Buildings file opened successfully." << endl;
        string vertex;
        while (getline(vfile, vertex)){
            addVertex(vertex);
        }
        vfile.close();
    }

    ifstream efile(efilename);
    if (!efile.is_open()){
        cout << "This file is empty." << endl;
    } else{
        string ignore_line;
        getline(efile, ignore_line);
        cout << "Connections file opened successfully." << endl;

        string edge;
        char delimiter = '|';
        while (getline(efile, edge)){
            stringstream ss(edge);

            string buildA;
            string buildB;
            getline(ss, buildA, delimiter);
            getline(ss, buildB, delimiter);
        
            addEdge(buildA, buildB);


        }
    efile.close();
    }
}

void Graph::bfsReachable(string start){
    //Unknown start error
    if (adjList.find(start) == adjList.end()){
        cout << "Building not found." << endl;
        return;
    }

    unordered_map<string, bool> visited;
    unordered_map<string, int> distance;
    queue<string> Q;

    visited[start] = true;
    distance[start] = 0;
    Q.push(start);

    while(!Q.empty()){
        string current = Q.front();
        Q.pop();
        cout << current << " (Distance: " << distance[current] << ")" << endl;

        for (const auto& neighbor : adjList[current]){
            if (!visited[neighbor]){
                visited[neighbor] = true;
                distance[neighbor] = distance[current] + 1;
                Q.push(neighbor);
            }
        }
    }

    cout << "Reachable: " << visited.size() << " of " << adjList.size() << " buildings" << endl;
}

void Graph::bfsShortestPath(string start, string end){
    if (adjList.find(start) == adjList.end() || adjList.find(end) == adjList.end()){
        cout << "Building(s) not found." << endl;
        return;
    }

    unordered_map<string, bool> visited;
    unordered_map<string, int> distance;
    queue<string> Q;

    cout << start << " to " << end << ":" << endl;

    visited[start] = true;
    distance[start] = 0;
    Q.push(start);

    while (!Q.empty()){
        string current = Q.front();
        Q.pop();

        if (current == end){
            break;
        }
        for (const auto& neighbor : adjList[current]){
            if (!visited[neighbor]){
                visited[neighbor] = true;
                distance[neighbor] = distance[current] + 1;
                Q.push(neighbor);
            }
        }
    }

    if (!visited[end]){
        cout << "No path between these buildings." << endl;
    }
    else if (start == end){
        cout << "0 connections." << endl;
    }
    else{

        cout << "Connections: " << distance[end] << endl;
    }

}

void Graph::connectivityReport(){
    int totalConnections = 0;
    vector<string> maxNode;
    vector<string> minNode;
    int maxConnections = 0;

    for (const auto& [node, neighbors] : adjList){
        int count = neighbors.size();
        if (count == 0){
            minNode.push_back(node);
        }
        totalConnections += count;

        if (count > maxConnections){
            maxNode.clear();
            maxConnections = count;
            maxNode.push_back(node);
        }
        else if (count == maxConnections){
            maxNode.push_back(node);
        }
    }

    cout << "Total buildings: " << adjList.size() << endl;
    cout << "Total connections: " << totalConnections / 2 << endl;

    cout << "Building(s) with the highest degree count (" << maxConnections << "): ";
    for (const auto& building : maxNode){
        cout << building << " ";
    }
    cout << endl;

    cout << "Isolated buildings: ";
    for (const auto& building : minNode){
        cout << building << " ";
    }
    cout << endl;

}


vector<string> Graph::getBuildingNames(){
    vector<string> buildingNames;
    for (const auto& [node, neighbors] : adjList){
        buildingNames.push_back(node);
    }
    return buildingNames;
}