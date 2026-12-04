#include "graph.h"
#include <vector>
#include <chrono> 
#include <iostream>
#include <cassert> 
#include <fstream> 

//times the function taken in as an argument, shortcut for repeat code 
template <typename Fun>
long long timeAlgorithm(Fun f) {
    auto start = std::chrono::high_resolution_clock::now();
    f(); 
    auto end = std::chrono::high_resolution_clock::now();
    auto time = end - start;
    auto ms = std::chrono::duration_cast<std::chrono::microseconds>(time).count();
    return ms; 
}

void assertTests(){
    Graph g = Graph(50, 100); 
    double astarDist = g.testMeAStar(g.getPointGraph()); 
    double dijkstraDist = g.testMeDijkstra(g.getPointGraph()); 
    assert(astarDist == dijkstraDist); 
}

//main function loop; writes results to csv file 
int main() { 

    assertTests();

    std::vector<int> ns = {100, 500, 1000, 5000, 10000, 20000}; //size of input
    std::vector<int> ks = {5, 10, 20, 50}; //# of neighbors
    int xyRange = 100; 

    std::ofstream file("_result.csv");

    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return 1;   
    }

    //report time in ms 
    file << "n,k,Dijkstra (ms),A* (ms)\n";

    //one trial of each n and k per algorithm 
    for (int n : ns) {
        std::cerr << "Constructing graph n=" << n << "\n";
        Graph g = Graph(n, xyRange);

        for (int k : ks) {
            std::cerr << "Building adjacency list k=" << k << "\n";
            g.clearAdjacencyList(); 
            g.fillAdjacencyList(k); 

            //TIME ALGORITHMS HERE 
            std::cerr << "Running Dijkstra...\n";
            long long dijkstra = timeAlgorithm(
                [&]() { return g.dijkstraAlgorithm(g.lexographicMin(), g.lexographicMax()); }
            );
            double dijk_ms = dijkstra / 1000.0;

            std::cerr << "Running A*...\n";
            long long astar = timeAlgorithm(
                [&]() { return g.aStarAlgorithm(g.lexographicMin(), g.lexographicMax()); }
            );
            double astar_ms = astar / 1000.0;

            std::cerr << "Finished n=" << n << ", k=" << k << "\n";

            file << n << "," << k << "," << dijk_ms << "," << astar_ms << "\n"; 
        }
    }

    file.close(); 

    return 0; 
}