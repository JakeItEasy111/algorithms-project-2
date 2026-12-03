#include "graph.h"
#include <vector>
#include <chrono> 
#include <iostream>
#include <cassert> 
#include <fstream> 

//times the function taken in as an argument, shortcut for repeat code 
template <typename F, typename... Args>
long long timeAlgorithm(F func, Args&&... args) {
    auto start = std::chrono::steady_clock::now();
    func(std::forward<Args>(args)...); 
    auto end = std::chrono::steady_clock::now();
    auto time = end - start;
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(time).count();
    return ns; 
}

//run testMe functions 
void assertTests(Graph g) {
    assert(g.testMeDijkstra(g.graph));
    assert(g.testMeAStar(g.graph));  
} 

//main function loop; writes results to csv file 
int main() { 
    assertTests(); //fails if either returns False  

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
        //important: generate graphs BEFORE starting timers on algorithms 

        for (int k : ks) {
            ; //TIME ALGORITHMS HERE 
        }
    }

    file.close(); 

    return 0; 
}