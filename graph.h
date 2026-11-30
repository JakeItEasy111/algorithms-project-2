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
        std::vector<double d> dijkstraAlgorithm(int neighborsK);  
        std::vector<double d> aStarAlgorithm(int neighborsK); 
        bool testMeDijkstra(std::vector<Point>); //testing function
        bool testMeAStar(std::vector<Point>);  //testing function 
        bool isEmpty() const; 
        void printGraph() const; //prints graph as-is
        void printShortestPath() const; //prints the entire path creates by either alg
        void printShortestPathLength() const; //prints smallest distances 
        void clearGraph(); //clears graph 
        ~Graph(); //just clears graph

    private: 
        std::vector<int> kNearestPoints(int k, Point s);  
        double euclideanDist(Point u, Point v); 
        Point lexographicMin (Point u, Point v); //pick the smallest x and break ties by y if needed
        double breakTie (Point u, Point v);  //break by smaller vertex index or x or y coordinate

    protected:
        int gSize; 
        std::vector<Point> pointGraph; 
        std::vector<std::vector<Edge>> adjacencyList; //after calculating k nearest, add weights to each here
        std::vector<double> shortestDists; 
        std::vector<Edge> shortestPath; 
}