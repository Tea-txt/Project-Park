//***********************************************************************************
// CSCI 3333 Spring 2026
// Instructor: Dr. Andres Figueroa
// Programming Assignment 3: National Parks
// Students Name:        and         SID#:
//
//***********************************************************************************

#ifndef DAG_h
#define DAG_h

#include <string>
#include <vector>
#include <algorithm>
#include <queue>
#include <set>
#include <unordered_map>
#include <climits>
using namespace std;


class DAG{
private:
    int V; // nuber of vertices
    int E; // number of edges
    
    // Vertex
    struct Vertex {
        string label;
        int distance;
        string predecessor;
    };
    
    // Custom functor for comparison vertices based on distance
    struct CompareVertex {
        bool operator()(const Vertex& u, const Vertex& v) const {
            return u.distance < v.distance;
        }
    };
    // List (priority queue) of verices with shortest distance from source and predecessor
    multiset<Vertex, CompareVertex> vertices_shortest_distance;
    
    vector<vector<int> > adjacency_matrix; //value at [i][j] is the distance between vertices i and j
    unordered_map<string, vector<Vertex> > adjacency_list; // the element "label" contains
                                                            // an array of vertices adjacent to "label"
    
    vector<string> vertex_labels;     // array of vertices' label in alphabetical order
    unordered_map<string, int> label_to_index;   // associative array of vertices' label in alphabetical order
                                                // with index number from 0..V-1
    
    vector<string> vertex_labels_topological; // array of vertices' label in topological order
    //for each vertex'name the topological order number is assigned
    unordered_map<string, int> label_to_index_topological;  // associative array of vertices' label in topological                                                        // order with index number from 0..V-1
    
    
    bool Topological_Sorting();
    void Initialize_DAG_Single_Source_Shortest_Path (string source);
    void DAG_Single_Source_Shortest_Paths(string source);
    int recursive_print_DAG_shortest_path(string source, string destination);
    void Initialize_Single_Source_Most_Visited_Parks (string source);
    void DP_Most_Visited_Parks_Paths(string source);
    void Dijkstra_Single_Source_Shortest_Paths(string source);
    
public:
    DAG(vector<string> labels, vector<vector<int> > weights);
    
    string toString() {
        string s = "\n";
        
        /*
        s += "Adjacency Matrix:\n";
        //s += " ";
        for (int i=0; i<V; i++)
            s += "\t" + vertex_labels[i];
        s += "\n";
        for (int i=0; i<V; i++) {
            s += vertex_labels[i];
            for (int j=0; j<V; j++){
                s += "\t" + to_string(adjacency_matrix[i][j]);
            }
            s += "\n";
        }
        */
        
        s += "\nAdjacency List:\n";
        unordered_map<string, vector<Vertex> >:: iterator itr;
        for (itr = adjacency_list.begin(); itr != adjacency_list.end(); itr++) {
            s += itr->first + ":\t"; // vertex's label
            vector<Vertex> adjacency_vertices = itr->second; // adjacency vertices of corresponding vertex
            for (std::vector<Vertex>::iterator element = adjacency_vertices.begin(); element != adjacency_vertices.end(); element++) {
                s += "(" + element->label + "," + to_string(element->distance) + ") ";
            }
            s += "\n";
        }
        return s;
    };
    
    void Print_Topological_Order();
    void DAG_Shortest_Path(string source, string destination);
    void DP_Most_Visited_Parks_Path(string source, string destination);
    void Dijkstra_Shortest_Path(string source, string destination);
};

DAG::DAG(vector<string> labels, vector<vector<int> > weights){
    V = (int)labels.size();
    vertex_labels = labels;
    for (int i=0; i<V; i++){
        label_to_index[vertex_labels[i]] = i;
    }
    for (int i=0; i<weights.size(); i++) // copy the vectors weight
        adjacency_matrix.push_back(weights[i]);
    
    // create the adjacency list
    int counter = 0; //count the number of edges
    for (int i = 0; i < weights.size(); i++)
    {
        vector<Vertex> adjacency_vertices;  //list of adjacency vertices of vertix i
        for (int j = 0; j < weights.size(); j++)
            if (weights[i][j] != 0) {
                Vertex vertex;
                vertex.label = vertex_labels[j];
                vertex.distance = weights[i][j];
                vertex.predecessor = "";    //this field is not needed for the adjacency list
                adjacency_vertices.push_back(vertex);
                counter++;
            }
        adjacency_list[vertex_labels[i]] = adjacency_vertices;
    }
    E = counter;
}

bool DAG::Topological_Sorting(){
    vertex_labels_topological.clear();
    label_to_index_topological.clear();
    vector<int> indegree;
    queue<int>  vertices_w_indegree_zero;
    
    //initializing the indegree vector for each vertex
    //if a vertex has in-degree 0 then it is inserted into the queue
    for (int column=0; column < V; column++){
        int indegree_counter = 0;
        for (int row=0; row < V; row++) {
            if ( adjacency_matrix[row][column] != 0 ){ // edge (row, column) exists in the graph
                indegree_counter++;
            }
        }
        indegree.push_back(indegree_counter); //in-degree value per vertex
        if ( indegree_counter == 0 ){ // if in-degree is zero then add it into the queue
            vertices_w_indegree_zero.push(column);
            
        }
    }
    
    // If the in-degree queue is empty then the graph doesn't correspond to a DAG
    if ( vertices_w_indegree_zero.empty() ) {
        vertex_labels_topological.clear();
        label_to_index_topological.clear();
        return false;
    }
    
    //remove one vertex from queue at each iteration
    //the order in which vertices are proccessed corresponds to the topological order
    while (!vertices_w_indegree_zero.empty()){
        int current_vertex = vertices_w_indegree_zero.front(); //the ith vertex in topological order
        vertex_labels_topological.push_back(vertex_labels[current_vertex]); // add the vertex name to the topological order list
        
        vertices_w_indegree_zero.pop(); // remove the vertex current_vertex from the graph
        // adjust the indegree for each adjacent vertex to current_vertex
        for (int column=0; column < V; column++ ){
            if ( adjacency_matrix[current_vertex][column] != 0 ) { // edge (current_vertex, column) exists in the graph
                indegree[column]--; //indegree is decremented for the adjacent vertex column
                if ( indegree[column] == 0 ) // if indegree becomes zero, add it to the queue
                    vertices_w_indegree_zero.push(column);
            }
        }
    }
    
    //check that all vertices have been processed
    if ( vertex_labels_topological.size() != V ) {
        // there is a cycle in the graph and therefore G is not a DAG
        vertex_labels_topological.clear();
        label_to_index_topological.clear();
        return false;
    }
    
    //initialize label_to_index_topological
    //for each vertex'name the topological order number is assigned
    for (int i=0; i<vertex_labels_topological.size(); i++){
        label_to_index_topological[vertex_labels_topological[i]] = i;
    }
    return true;
}


void DAG::Print_Topological_Order(){
    if ( !Topological_Sorting() ) {
        cout << "\n\nThe graph is not a directed acyclic graph\n\n";
        return;
    }
    
    cout << "\n\nPrinting vertices in topological order:\n";
    for (int i=0; i<vertex_labels_topological.size(); i++)
        cout << i << ".\t" << vertex_labels_topological[i] << endl;
    cout << endl;
}

void DAG::Initialize_DAG_Single_Source_Shortest_Path (string source){
    if ( !Topological_Sorting() ) {
        cout << "\n\nThe graph is not a directed acyclic graph\n\n";
        return;
    }
    
    //initialize single source
    vertices_shortest_distance.clear();
    for ( int i=0; i < vertex_labels_topological.size(); i++ ) {
        Vertex vertex;
        vertex.label = vertex_labels_topological[i];
        vertex.distance = (vertex.label == source)? 0 : INT_MAX;
        vertex.predecessor = "";
        vertices_shortest_distance.insert(vertex);
    }
}


void DAG::DAG_Single_Source_Shortest_Paths(string source) {
    
    Initialize_DAG_Single_Source_Shortest_Path(source);
    
    //for each vertex u taken in topological order
    for ( int i=0; i < vertex_labels_topological.size(); i++ ){
        string uLabel=vertex_labels_topological[i];
        // find vertex u in vertices_shortest_distance
        auto it = find_if(vertices_shortest_distance.begin(),vertices_shortest_distance.end(),
                          [uLabel](const Vertex& vertex) {return vertex.label == uLabel;});
        Vertex u = {it->label,it->distance,it->predecessor};
        vector <Vertex> adjacency_vertices = adjacency_list[uLabel]; // adjacency vertices of u
        // for each adjacent vertex v of u
        for ( int j=0; j < adjacency_vertices.size(); j++) {
            string vLabel = adjacency_vertices[j].label;
            // find vertex v in vertices_shortest_distance
            it = find_if(vertices_shortest_distance.begin(),vertices_shortest_distance.end(),
                              [vLabel](const Vertex& vertex) {return vertex.label == vLabel;});
            Vertex v = {it->label,it->distance,it->predecessor};
            
            // if v.d > u.d + w(u,v), relaxes the edge
            if ( v.distance > u.distance + adjacency_matrix[label_to_index[uLabel]][label_to_index[vLabel]]) {
                // relaxed edge
                // in order to update value distance in vertex
                // the vertex has to be removed and then re-inserted with the new value
                vertices_shortest_distance.erase(it);
                // update distance and predecessor
                v = {vLabel,u.distance + adjacency_matrix[label_to_index[uLabel]][label_to_index[vLabel]],uLabel};
                vertices_shortest_distance.insert(v);
            }
        }
    }
}



int DAG::recursive_print_DAG_shortest_path(string source, string destination) {
    if ( vertices_shortest_distance.empty() )
        return -1;
    if ( source == destination ) {
        cout << destination;
        return 0;
    }
    else {
        // find vertex destination in vertices_shortest_distance
        auto it = find_if(vertices_shortest_distance.begin(),vertices_shortest_distance.end(),
                          [destination](const Vertex& vertex) {return vertex.label == destination;});
        if (it->predecessor == "") {
            cout << "\n\nNo path from " << source << " to " << destination << " exists.\n\n";
            return -1;
        }
        else {
            int distance = recursive_print_DAG_shortest_path(source, it->predecessor);
            if ( distance != -1 ) {
                cout << " -> " << destination;
                //distance between the predecessor and the destination
                int weight = adjacency_matrix[label_to_index[it->predecessor]][label_to_index[destination]];
                distance += weight;
                return distance;
            }
            else
                return -1;
        }
    }
}


void DAG::DAG_Shortest_Path(string source, string destination) {
    DAG_Single_Source_Shortest_Paths(source);
    cout << "\n\nPrinting the shortest path using the DAG Shortest Path Algorithm from "
        << source << " to " << destination << ":" << endl;
    int total_distance = recursive_print_DAG_shortest_path(source, destination);
    cout << "\nThe total distance is: " << total_distance << "miles.\n\n";
}


void DAG::Initialize_Single_Source_Most_Visited_Parks (string source){
    
    if ( !Topological_Sorting() ) {
        cout << "\n\nThe graph is not a directed acyclic graph\n\n";
        return;
    }
    
    //initialize single source
    vertices_shortest_distance.clear();
    for ( int i=0; i < vertex_labels_topological.size(); i++ ) {
        Vertex vertex;
        vertex.label = vertex_labels_topological[i];
        vertex.distance = (vertex.label == source)? 0 : INT_MIN;
        vertex.predecessor = "";
        vertices_shortest_distance.insert(vertex);
    }
}


void DAG::DP_Most_Visited_Parks_Paths(string source) {
    
    Initialize_Single_Source_Most_Visited_Parks(source);
    
    //for each vertex u taken in topological order
    for ( int i=0; i < vertex_labels_topological.size(); i++ ){
        string uLabel=vertex_labels_topological[i];
        // find vertex u in vertices_shortest_distance
        auto it = find_if(vertices_shortest_distance.begin(),vertices_shortest_distance.end(),
                          [uLabel](const Vertex& vertex) {return vertex.label == uLabel;});
        Vertex u = {it->label,it->distance,it->predecessor};
        vector <Vertex> adjacency_vertices = adjacency_list[uLabel]; // adjacency vertices of u
        // for each adjacent vertex v of u
        for ( int j=0; j < adjacency_vertices.size(); j++) {
            string vLabel = adjacency_vertices[j].label;
            // find vertex v in vertices_shortest_distance
            it = find_if(vertices_shortest_distance.begin(),vertices_shortest_distance.end(),
                              [vLabel](const Vertex& vertex) {return vertex.label == vLabel;});
            Vertex v = {it->label,it->distance,it->predecessor};
            
            // if v.d < u.d + 1, choosing this edge increases
            // the number of vertices in the path to reach v from the source
            if ( v.distance < u.distance + 1 ) {
                // update most visited parks of vertex v passing thru edge u -> v
                vertices_shortest_distance.erase(it);
                // update distance and predecessor
                v = {vLabel,u.distance + 1,uLabel};
                vertices_shortest_distance.insert(v);
            }
        }
    }
}


void DAG::DP_Most_Visited_Parks_Path(string source, string destination) {
    DP_Most_Visited_Parks_Paths(source);
    cout << "\n\nPrinting the path that visits the most number of national parks from " << source << " to " << destination << ":" << endl;
    int total_distance = recursive_print_DAG_shortest_path(source, destination);
    cout << "\nThe total distance is: " << total_distance << " miles.\n\n";
}


void DAG::Dijkstra_Single_Source_Shortest_Paths(string source){
    vertices_shortest_distance.clear();
    //COMPLETE YOUR CODE HERE
}

void DAG::Dijkstra_Shortest_Path(string source, string destination) {
    Dijkstra_Single_Source_Shortest_Paths(source);
    cout << "\n\nPrinting the shortest path using the Dijkstra's algorithm from "
        << source << " to " << destination << ":" << endl;
    int total_distance = recursive_print_DAG_shortest_path(source, destination);
    cout << "\nThe total distance is: " << total_distance << " miles.\n\n";
}


#endif /* DAG_h */
