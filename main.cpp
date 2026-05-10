//***********************************************************************************
// CSCI 3333 Spring 2026
// Instructor: Dr. Andres Figueroa
// Programming Assignment 3: National Parks
// Students Name:        and         SID#:
//
//***********************************************************************************

#include <iostream>
#include <string>
#include <fstream>

#include "DAG.h"

using namespace std;


int main()
{
    ifstream parks("DAG-national-parks.txt"); //file containing the adjacency
                                             // matrix of pairwise distances of national parks
    string line;
    vector<string> np_names;
    vector<vector<int> > adjacency_matrix;
    //unordered_map<int, vector<int> > adj;
    int pos = 0;
    
    // Checks if the file is openable
    if (!parks.is_open()) {
      cout << "Unable to open file";
      exit(1);
    }
    
    // Read the first row, which contains the names of national parks listed in alphabetical order
    getline(parks, line);
    // parse the line. Names are separated by tab spaces
    string rest = line.substr(0);
    pos = (int)rest.find('\t');
    while (pos != -1 ) {
        // insert each np name into the vector "np_names"
        np_names.push_back(rest.substr(0, pos));
        rest = rest.substr(pos + 1);
        pos = (int)rest.find('\t');
    }
    pos = (int)rest.find('\r');
    np_names.push_back(rest.substr(0, pos)); // insert the last name in the line
    //char c; // read the new line character
    //parks >> c;
    
    int w; // local variable to read distance
    for (int i = 0; i<np_names.size(); i++) {
        vector<int> row; // temporal variable to store each distance row
        for (int j=0; j< np_names.size(); j++) {
            parks >> w;
            row.push_back(w);
        }
        //insert each row into the
        adjacency_matrix.push_back(row);
    }
    
    // create a DAG with np_names as vertices' labels and adjacency_matrix as edges
    DAG NP(np_names, adjacency_matrix);
    cout << NP.toString();
    
    //print a topological order
    NP.Print_Topological_Order();
    
    // find a shortest path from souce to destination using the DAG_Shortest_Path algorithm
    NP.DAG_Shortest_Path("\"North Cascades, WA\"", "\"Biscayne, FL\"");
    
    // find a route with the most number of parks along the route
    NP.DP_Most_Visited_Parks_Path("\"North Cascades, WA\"", "\"Biscayne, FL\"");

    // find a shortest path from souce to destination using the Dijkstra Shortest_Path algorithm
    NP.Dijkstra_Shortest_Path("\"North Cascades, WA\"", "\"Biscayne, FL\"");
    return 0;
}
