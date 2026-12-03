#include "graph.h"
#include "util.h"
#include <vector>
#include <iostream>
#include <cmath> 
#include <limits>
#include <algorithm> 

//constructor
Graph::Graph(int n, int range, int k){ 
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
    gSize = n;
    pointGraph.reserve(n);
    adjacencyList = std::vector<std::vector<Edge>>(n);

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
double Graph::dijkstraAlgorithm(int start, int target){
    if (start == target) return 0

    //use adjacency list for neighboring vertices 
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<float, int>>, std::greater<>> pq;
    //determines which vertex to explore next
    std::vector<double> d = std::vector<double>(gSize, std::numeric_limits<double>::infinity()); 
    //stores shortest dists from source to every vertex

    //initialization 
    d[start] = 0;
    pq.push({0.0, start});

    //extract from pq/heap 
    while (!pq.empty()) {

        //pop next  
        auto [dist, u] = pq.top();
        pq.pop(); 

        if (dist > d[u]) continue;

        //relaxation 
        for (const Edge& e : adjacencyList[u]) {

            int v = e.v_idx;
            double w = e.weight;

            double newDist = d[u] + w;

            if (newDist < d[v]) {
                d[v] = newDist;
                pq.push({d[v], v});
            }
        }
    }

    return d[target];
}

//set start/target as lexographic min/max 
double Graph::aStarAlgorithm(int start, int target){
    if (start == target) return 0

    //use adjacency list for neighboring vertices 
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<float, int>>, std::greater<>> f;
    //determines which vertex to explore next
    std::vector<double> d = std::vector<double>(gSize, std::numeric_limits<double>::infinity()); 
    //stores shortest dists from source to every vertex
    std::vector<double> h = std::vector<double>(gSize); 
    //euclidean distance to target t 

    //initialization 
    Point t = pointGraph[target]; 
    d[start] = 0;
    h[target] = 0; 
    f.push(euclideanDist(start, t));

    //extract from pq/heap 
    while (!f.empty()) {

        //pop next  
        auto [heur, u] = f.top();
        f.pop(); 

        if (heur > h[u]) continue;

        double heuristic = euclideanDist(pointGraph[u], t);
        h[u] = heuristic; 
        double priority = d[u] + heuristic; 
        f.push({priority, u});

        //relaxation 
        for (const Edge& e : adjacencyList[u]) {

            int v = e.v_idx;
            double w = e.weight;

            double newDist = d[u] + w;

            if (newDist < d[v]) {
                d[v] = newDist;
                f.push({(d[v] + h[v]), v});
            }
        }
    }

    return d[target];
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

std::vector<Edge> Graph::kNearestPoints(int k, int src_idx) 
{
    Point src = pointGraph[src_idx]; 
    std::vector<std::pair<double, int>> distancePairs; 
    std::vector<Edge> closestK; 

    //populate list of distances 
    for (int i = 0; i < gSize; i++) { 
        if (i == src_idx) continue; //don't add src to distancePairs at all 

        Point p = pointGraph[i];
        
        double d = euclideanDist(p, src); 
        distancePairs.push_back({d, i}); 
    }

    //no  need to break ties, std::sort actually sorts lexographically already
    // by distance, then index 
    std::sort(distancePairs.begin(), distancePairs.end()); 

    //take shortest distance k as the indices of the points 
    for( int i = 0; i < std::min(k, gSize); i++) {
        closestK.push_back({src_idx, distancePairs[i].second, distancePairs[i].first});  
    }
    
    return closestK; 
}

double Graph::euclideanDist(Point u, Point v)
{
    double dx = u.x - v.x;
    double dy = u.y - v.y;
    return std::sqrt((dx*dx) + (dy*dy)); 
}

int Graph::lexographicMin ()
{
    Point lxgMin = pointGraph[0];
    int minIdx = 0;

    for (int i = 1; i < gSize; i++) {
        Point p = pointGraph[i]; 
        Point prev = pointGraph[minIdx]; 
        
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


