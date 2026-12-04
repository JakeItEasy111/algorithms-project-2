#include "graph.h"
#include "util.h"
#include <vector>
#include <iostream>
#include <cmath> 
#include <limits>
#include <algorithm> 
#include <queue>

//constructor
Graph::Graph(int n, int range){ 
    generateGraph(n, range); 
}

void Graph::fillAdjacencyList(int k){
    adjacencyList = std::vector<std::vector<Edge>>(gSize);
    //calculate euclidean distance to k nearest points and add as edges 
    for (int i = 0; i < gSize; i++) {
        std::vector<Edge> kNearest = kNearestPoints(k, i); 
        for (Edge np_edge : kNearest) {
            adjacencyList.at(i).push_back(np_edge);
        }
    }
}

void Graph::generateGraph(int n, int range){
    
    //create graph
    gSize = n;
    pointGraph.reserve(n);
    predecessors.assign(n, -1);

    //sample n random points as long and lat 
    for (int i = 0; i < n; i++) {
        addPoint(Util::randomInRange(range), Util::randomInRange(range)); 
    }
}

void Graph::addPoint(int x, int y) {
    Point p = {x, y}; 
    pointGraph.push_back(p); 
}

//add edge v, w to adjacencyList[u] 
// undirectional 
void Graph::addEdge(int u, int v, double w) {
    Edge e = {u, v, w}; 
    Edge e2 = {v, u, w};

    adjacencyList[u].push_back(e);
    adjacencyList[v].push_back(e2); 
}

//set start/target as lexographic min/max 
double Graph::dijkstraAlgorithm(int start, int target){
    if (start == target) return 0;

    //use adjacency list for neighboring vertices 
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<>> pq;
    //determines which vertex to explore next
    std::vector<double> d = std::vector<double>(gSize, std::numeric_limits<double>::infinity()); 
    //stores shortest dists from source to every vertex

    //initialization 
    d[start] = 0;
    pq.push({0.0, start});
 
    while (!pq.empty()) {

        //pop u  
        auto [dist, u] = pq.top();
        pq.pop(); 

        if (dist > d[u]) continue; 

        if (u == target) break; 

        //relaxation 
        for (const Edge& e : adjacencyList[u]) {

            int v = e.v_idx; //to-node 
            double w = e.weight; //distance 

            double newDist = dist + w;

            if (newDist < d[v]) {
                d[v] = newDist;
                predecessors[v] = u;

                pq.push({d[v], v});
            }
        }
    }
    return d[target];
}

//set start/target as lexographic min/max 
double Graph::aStarAlgorithm(int start, int target){
    if (start == target) return 0;

    //use adjacency list for neighboring vertices 
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<>> f;
    //determines which vertex to explore next
    std::vector<double> d = std::vector<double>(gSize, std::numeric_limits<double>::infinity()); 
    //stores shortest dists from source to every vertex
    std::vector<double> h = std::vector<double>(gSize); 
    //euclidean distance to target t 

    //initialization 
    Point t = pointGraph[target]; 
    d[start] = 0;
    h[target] = 0; 
    f.push({euclideanDist(pointGraph[start], t), start});

    for (int i = 0; i < gSize; i++) {
        h[i] = euclideanDist(pointGraph[i], t);
    }

    //extract from heap keyed by f 
    while (!f.empty()) {

        //pop u  
        auto [prio, u] = f.top();
        f.pop(); 

        if (prio > d[u] + h[u]) continue; //not sure if this should still check for distance? 

        if (u == target) break; 

        //relaxation 
        for (const Edge& e : adjacencyList[u]) {

            int v = e.v_idx;
            double newDist = d[u] + e.weight;

            if (newDist < d[v]) {
                d[v] = newDist;
                predecessors[v] = u;

                f.push({(d[v] + h[v]), v});
            }
        }
    }

    return d[target];
}

double Graph::testMeDijkstra(std::vector<Point> points, int k){
    int n = points.size(); 
    pointGraph = points; 
    gSize = n; 
    predecessors.assign(n, -1);
    adjacencyList = std::vector<std::vector<Edge>>(n);

    fillAdjacencyList(k); 
    return dijkstraAlgorithm(lexographicMin(), lexographicMax());
}

double Graph::testMeAStar(std::vector<Point> points, int k){
    int n = points.size(); 
    pointGraph = points; 
    gSize = n; 
    predecessors.assign(n, -1);
    adjacencyList = std::vector<std::vector<Edge>>(n);

    fillAdjacencyList(k); 
    return aStarAlgorithm(lexographicMin(), lexographicMax());
}


bool Graph::isEmpty() const {
    if (gSize == 0) return true; else return false; 
} 

//make sure to print max_double as INF
void Graph::printGraph() const {
    if (isEmpty()) return; 

    for (const Point& p : pointGraph){
        std::cout << "(" << p.x << "," << p.y << ") "; 
    }
}

void Graph::printShortestPath(int src, int target) const {
    printGraph(); 

    int node = target; 
    std::vector<int> path; 
    while (predecessors[node] != node) {
        path.push_back(node);
        node = predecessors[node];
    }
    std:: reverse(path.begin(), path.end());

    for (int node : path){
        std::cout << node << " "; 
    }
}

std::vector<Point> Graph::getPointGraph() const {
    return pointGraph; 
}

void Graph::clearAdjacencyList(){
    if (adjacencyList.size() == 0) return;

    for(int i = 0; i < gSize; i++){
        adjacencyList[i].clear();
    }
    adjacencyList.clear(); 
}

void Graph::clearGraph() {
    pointGraph.clear(); 
    gSize = 0; 
    clearAdjacencyList(); 
}

//destructor
Graph::~Graph(){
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
        
        if ((p.x < prev.x) || (p.x == prev.x && p.y < prev.y)) {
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
        
        if ((p.x > prev.x) || (p.x == prev.x && p.y > prev.y)) {
            lxgMax = p; 
            maxIdx = i; 
        }
    }
    return maxIdx; 
}
