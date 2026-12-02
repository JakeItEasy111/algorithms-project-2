#include "graph.h"
#include "util.h"
#include <vector>
#include <iostream>
#include <cmath> 
#include <limits>
#include <algorithm> 

//PUBLIC MEMBER FUNCTIONS

//constructor
Graph::Graph(int n, int range, int k){
    gSize = n; 
    generateGraph(n, range); 

    //calculate euclidean distance to k nearest points and add as edges 
    for (int i = 0; i < gSize; i++) {
        Point p = pointGraph.at(i);
        std::vector<Edge> kNearest = kNearestPoints(k, p); 
        for (Edge np_edge : kNearest) {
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
// undirectional 
void addEdge(int u, int v, double w) {
    Edge e = {u, v, w}; 
    Edge e2 = {v, u, w};

    adjacencyList[u].push_back(e);
    adjacencyList[v].push_back(e2); 
}

//set start/target as lexographic min/max 
std::vector<double> Graph::dijkstraAlgorithm(int start, int target){
    
    ;
}

//set start/target as lexographic min/max 
std::vector<double> Graph::aStarAlgorithm(int start, int target){
    ;
}

bool Graph::testMeDijkstra(std::vector<Point>){
    return true //REPLACE ME




}

bool Graph::testMeAStar(std::vector<Point>){
    return true; //REPLACE ME




}

bool Graph::isEmpty() const {
    if (gSize == 0) return true; 
} 

//make sure to print max_double as INF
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
    for(int i = 0; i < gSize; i++){
        pointGraph[i].clear(); 
        adjacencyList[i].clear();
    }
    pointGraph.clear(); 
    adjacencyList.clear(); 
    smallestWeight.clear(); 
    gSize = 0; 
}

//destructor
~Graph::Graph(){
    clearGraph(); 
};

// PRIVATE MEMBER FUNCTIONS

std::vector<int> Graph::kNearestPoints(int k, int src_idx) 
{
    Point src = pointGraph[src_idx]; 
    std::vector<std::pair<double, int>> distancePairs; 
    std::vector<int> closestK; 

    //populate list of distances 
    for (int i = 0; i < gSize; i++) { 
        Point p = pointGraph[i];
        
        double d = euclideanDist(p, src); 
        distancePairs.push_back({d, i}); 
    }

    //no  need to break ties, std::sort actually sorts lexographically already
    // by distance, then index 
    std::sort(distancePairs.begin(), distancePairs.end()); 

    //take shortest distance k as the indices of the points 
    for( int i = 0; i < std::min(k, gSize); i++) {
        closestK.push_back(distancePairs[i].second);  
    }
    
    return closestK; 
}

double Graph::euclideanDist(Point u, Point v)
{
    double norm = std::pow((u.x - v.x), 2) - std::pow((u.y - v.y), 2);
    return std::sqrt(norm); 
}

int Graph::lexographicMin ()
{
    Point lxgMin = pointGraph[0];
    int minIdx = 0;

    for (int i = 1; i < gSize; i++) {
        Point p = pointGraph[i]; 
        Point prev = pointGraph[maxIdx]; 
        
        if (p.x < prev.x) || (p.x == prev.x && p.y < prev.y) {
            lxgMin = p; 
            minIdx = i; 
        }
    }
    return minIdx; 
}

int Graph::lexographicMax ()
{
    Point lxgMax = pointGraph[0];
    int maxIdx = 0;


    for (int i = 1; i < gSize; i++) {
        Point p = pointGraph[i]; 
        Point prev = pointGraph[maxIdx]; 
        
        if (p.x > prev.x) || (p.x == prev.x && p.y > prev.y) {
            lxgMax = p; 
            maxIdx = i; 
        }
    }
    return maxIdx; 
}