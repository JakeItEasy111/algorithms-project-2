#pragma once
#include <vector>
#include "util.h"

struct Point {
    int x;
    int y; 
}; 

struct Edge {
    int u_idx; 
    int v_idx; 
    double weight; 
};

class Graph {

    public:

        Graph(int n, int range); //prepares graphs for dijkstra and A*
        void generateGraph(int vertices, int range); //generates points 
        void fillAdjacencyList(int k); 
        void addPoint(int x, int y);
        void addEdge(int u, int v, double w); 
        int lexographicMin(); //pick the smallest x and break ties by y if needed
        int lexographicMax(); //pick the largest x and break ties by y if needed
        double dijkstraAlgorithm(int start, int target);  
        double aStarAlgorithm(int start, int target); 
        double testMeDijkstra(std::vector<Point> points, int k=10); //testing function
        double testMeAStar(std::vector<Point> points, int k=10);  //testing function 
        bool isEmpty() const; 
        void printGraph() const; //prints graph as-is
        void printShortestPath(int src, int target) const;
        std::vector<Point> getPointGraph() const; 
        void clearAdjacencyList(); //clears adjacency list 
        void clearGraph(); //clears graph 
        ~Graph(); //just clears graph

    private: 
        std::vector<Edge> kNearestPoints(int k, int src_idx);  
        double euclideanDist(Point u, Point v); 

    protected:
        int gSize;

        std::vector<Point> pointGraph; //for storing actual x, y coordinates of points  
        std::vector<std::vector<Edge>> adjacencyList; //after calculating k nearest, add weights to each here
        std::vector<int> predecessors; // for reconstructing shortest paths 
};

