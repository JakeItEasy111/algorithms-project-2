# algorithms-project-2
Djikstra's vs A-Star Routing

# AUTHOR INFORMATION

Name: Jacob Hoffmann
PID: P101128435 

# LANGUAGE AND REQUIREMENTS

Written in C++, only std library required 
Install g++ or another C++ compiler and run the commands below in the terminal 
My results were measured on a Lenovo Legion Pro with an Intel Core Ultra 7 255HX and 32GB RAM for reference. 

# RUN INSTRUCTIONS

Run the following commands in terminal within the project root: 

g++ *.cc -o a.out -Wall -Werror
./a.out

# SETTING N & K

Running ./a.out will generate data for the plots
However, using the class you can set n and k very easily and run your own tests
Graph.generateGraph(int n, int range) takes input size n and range, which is inclusive from 0 to range 
Graph.fillAdjacencyList(int k) sets k, fills adjacency list accordingly with kNearestPoints

# GRAPHING

Running the main function will write data to the output.csv file in this folder. 
I took this file into excel and created plots for different k 
using the command =FILTER(A2:D100, B2:B100=k) for all values of k
I then created a scatter plot for each of these datasets

# TEST FUNCTIONS

TestMeDijkstra(points, k=10) and TestMeAStar(points,  k=10) are two functions in the Graph class implemented for grading 
They are used once within my program to guaruntee precision before running the algorithms for all n and k. 

