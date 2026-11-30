#include "graph.h"
#include "util.h"
#include <vector>
#include <iostream>
#include <limits>

//PUBLIC MEMBER FUNCTIONS

//constructor
Graph::Graph(int n, int range, int k){
    gSize = n; 
    generateGraph(n, range); 

    //calculate euclidean distance to k nearest points and add as edges 
    for (int i = 0; i < gSize; i++) {
        Point p = pointGraph.at(i);
        std::vector<Edge> kNearest = kNearestPoints(k, p); 
        for (np_edge : kNearest) {
            adjacencyList.at(i).push_back(np_edge);
        }
    }
}

void Graph::generateGraph(int n, int range){
    
    //create graph
    pointGraph = std::vector<Point>(n);
    smallestWeight = std::vector<double>(size, std::numeric_limits<double>::max());

    //sample n random points as long and lat 
    for (int i = 0; i < n; i++) {
        addPoint(Util.randomInRange(range), Util.randomInRange(range)); 
    }
}

void Graph::addPoint(int x, int y) {
    Point p = {x, y}; 
    pointGraph.push_back(p); 
}

//add edge v, w to adjacencyList[u] 
void addEdge(int u, int v, double w) {
    ;
}

std::vector<double d> Graph::dijkstraAlgorithm(int neighborsK){
    ;
}

std::vector<double d> Graph::aStarAlgorithm(int neighborsK){
    ;
}

bool Graph::testMeDijkstra(std::vector<Point>){
    ;
}

bool Graph::testMeAStar(std::vector<Point>){
    ;
}

bool Graph::isEmpty() const {
    if (gSize == 0) return true; 
} 

void Graph::printGraph() const {
    ;
}
 
void Graph::printShortestPath() const {
    ;
}

void Graph::printShortestPathLength() const {
    ;
}

void Graph::clearGraph() {
    ;
}

//destructor
~Graph::Graph(){
    clearGraph(); 
};

// PRIVATE MEMBER FUNCTIONS

std::vector<Point> Graph::kNearestPoints(int k, Point s) 
{
    ;
}

double Graph::euclideanDist(Point u, Point v)
{
    ;
}

Point Graph::lexographicMin (Point u, Point v)
{
    ;
}

double Graph::breakTie (Point u, Point v)
{
    ;
}