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

        Graph(int n, int range, int k); //prepares graphs for dijkstra and A*
        void generateGraph(int vertices, int range); //generates points 
        void addPoint(int x, int y);
        void addEdge(int u, int v, double w); 
        std::vector<double> dijkstraAlgorithm(int start, int target);  
        std::vector<double> aStarAlgorithm(int start, int target); 
        bool testMeDijkstra(std::vector<Point>); //testing function
        bool testMeAStar(std::vector<Point>);  //testing function 
        bool isEmpty() const; 
        void printGraph() const; //prints graph as-is
        void printShortestPath() const; //prints the entire path creates by either alg
        void printShortestPathLength() const; //prints smallest distances 
        void clearGraph(); //clears graph 
        ~Graph(); //just clears graph

    private: 
        std::vector<int> kNearestPoints(int k, int src_idx);  
        double euclideanDist(Point u, Point v); 
        int lexographicMin(); //pick the smallest x and break ties by y if needed
        int lexographicMax(); //pick the largest x and break ties by y if needed

    protected:
        int gSize;

        std::vector<Point> pointGraph; 
        std::vector<std::vector<Edge>> adjacencyList; //after calculating k nearest, add weights to each here
        std::vector<double> shortestDists; 
        std::vector<Edge> shortestPath; 
        std::vector<int> predecessors;
};