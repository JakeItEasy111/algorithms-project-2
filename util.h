#pragma once 
#include <vector>
#include <iostream> 
#include <random>

class Util {

public: 
    static int randomInRange(int range){
        if (range < 0) return 0; 
        static std::mt19937 gen(std::random_device{}());

        //generate num from 0 to k, inclusive 
        std::uniform_int_distribution<int> dist(0, range);

        return dist(gen);
    }
};