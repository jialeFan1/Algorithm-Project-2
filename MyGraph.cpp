#include <iostream>
#include <queue>
#include <vector>
#include "MyGraph.h"

using namespace std;

vector<vector<pair<int, float>>> adj;
// 2D Vector - adjacency
// vector<pair<int, float>> (the element of this 2D vector adj)
// is a vector with each element is a pair object that contains two elements( an integer and a float )
// int is the vertex, the float is the weight of that edge.
// **************************************************************
// vector<vector<pair<int, float>>>, here, each element (vector) represents all edges adjacent to a vertex.
// The size of this 2D vector = the number of vertices + 1
// **************************************************************

// Edge 1-2 with weight 1.5
// Edge 1-3 with weight 2.7
// Edge 2-4 with weight 3.8
// Edge 3-4 with weight 2.5
//
//adj = [
//(index 0) [ empty ]
//(index 1) [(2, 1.5), (3, 2.7)],  // edges from vertex 1 to vertices 2 and 3
//(index 2) [(1, 1.5), (4, 3.8)],  // edges from vertex 2 to vertices 1 and 4
//(index 3) [(1, 2.7), (4, 2.5)],  // edges from vertex 3 to vertices 1 and 4
//(index 4) [(2, 3.8), (3, 2.5)]   // edges from vertex 4 to vertices 2 and 3
//]

ostream &operator<<(ostream &os, const Link &l) {
    os << l.v1 << " " << l.v2 << " " << l.w;
    return os;
}

MyGraph::MyGraph() {
}

MyGraph::MyGraph(const MyGraph &) {
}

bool MyGraph::addEdge(int a, int b, float w) {
    int max_index = max(a, b); // if a > b return a, if b > a return b.
    if (max_index >= adj.size()) {
        adj.resize(max_index + 1); // resize to (max_index + 1).
    } // for resize the 2D vector adj

    if (a < 0 || b < 0) {
        return false;
    }

    // using the structure of adj
    adj[a].push_back({b, w});
    adj[b].push_back({a, w});

    return true;
}

void MyGraph::output(ostream &os) {
    os << adj.size() - 1 << '\n'; // Number of vertices
    for (int i = 1; i < adj.size(); ++i) {
        // Starts a loop go through each vertex.
        // The loop starts from 1 because ignore the index 0.
        for (auto &[v, w]: adj[i]) {
            // This loop go through each pair in adj[i],
            // Each pair represents an edge from vertex i to vertex v with weight w.
            if (i < v) { // this if statement (i < v) is to avoid repeating.
                os << i << ' ' << v << ' ' << w << '\n';
            }
        }
    }
}

pair<vector<pair<int, int>>, float> MyGraph::MST() {
    // Using Prim greedy algo & uses an adjacency list (adj) to represent the graph
    vector<pair<int, int>> mstEdges;
    // This vector stores the edges that are included in the MST.
    // Each edge repersents as a pair of vertices that the edge connects.
    float totalWeight = 0.0;

    vector<bool> visited(adj.size(), false);
    // create a vector of false of size adj, because none of the vertex has been visited yet.
    // This vector will use to tracks if each vertex has been visited or not during construction of the MST.

    using Edge = pair<float, pair<int, int>>;
    //For convenience, Edge = a pair that includes a float (the weight of the edge) and another pair of int (the vertices that the edge connects).

    priority_queue<Edge, vector<Edge>, greater<Edge>> q;
    // Used data structure - priority_queue.
    // it creates a queue to store the edges that, edges with smaller weights have higher priority and always on top().

    // Start from vertex 0
    visited[1] = true;
    for (auto &[v, w]: adj[1]) {
        q.push({w, {1, v}});
    } //  This loop pushes all the edges connected to vertex 1 into the priority queue.

    while (!q.empty()) { // This while loop continues until there are no more edges in the priority queue.
        auto [w, vertices] = q.top(); // Gets the edge with the smallest weight from the priority queue q.
        // q.top() returns an Edge - which is = pair<float, pair<int, int>>;

        q.pop(); // Removes the top element from the priority queue.

        auto [u, v] = vertices; // sign the vertices (pair<int, int>) to u & v for later on use.

        if (visited[v]) continue; //  If the vertex v has already been visited (included in the MST),
        // skip the rest of this iteration and move on to the next edge in the priority queue.
        visited[v] = true; // mark the vertex v as visited

        totalWeight += w;
        mstEdges.push_back({u, v}); // Add the edge to vector of MST edges.

        for (auto &[next_v, next_w]: adj[v]) { // Starts a loop over all edges connected to the vertex v in adjacency list adj.
            if (!visited[next_v]) { // For each connected vertex next_v, check if it has not been visited (not included in the MST).
                q.push({next_w, {v, next_v}});
                // If the connected vertex next_v hasn't been visited, add the edge from v to next_v to priority queue q.
            }
        }
    }

    return make_pair(mstEdges, totalWeight);
    //Returns a pair that includes the edges of the MST and the total weight of these edges.
}


pair<vector<int>, vector<Link>> Prog2(vector<float> satcost, vector<Link> linkcost) {
    // This function uses Prim's algorithm
    int n = satcost.size() - 1; // Gets the total number of houses, size -1 because 0.0 at index 0;
    vector<bool> inMST(n + 1, false); // Creates a vector use to track whether a house is included in the MST.
    vector<float> cost(n + 1); // Creates a vector to store the current minimum cost to connect each house.
    vector<int> connected(n + 1); // Creates a vector to keep track of which house each house is currently connected to.
    vector<int> satelliteHouses; // Initializes an empty vector to store the houses that will be connected with satellite.
    vector<Link> cableLinks; //  Initializes an empty vector to store the links that will be used to connect houses with cable.

    // initialize
    for (int i = 1; i <= n; i++) { // This loop goes through each house from 1 to n.
        cost[i] = satcost[i]; // For each house, the initial cost = its satellite cost.
        connected[i] = i; // Each house is initially connected to itself (with satellite).
    }

    // start building MST
    for (int i = 1; i <= n; i++) {
        int u = -1; // 'u' will keep track of the house with the smallest connection cost that is not yet in the MST.
        for (int j = 1; j <= n; j++) { //  This loop iterates over all the houses.
            if (!inMST[j] && (u == -1 || cost[j] < cost[u])) {
                u = j; // If the house j is not yet in the MST and its cost is smaller than the current smallest cost,
                // then j becomes the new house with the smallest cost.
            }
        }
        inMST[u] = true; // The house u with the smallest cost is now included in the MST.

        if (connected[u] == u) {
            satelliteHouses.push_back(u);
        } else {
            cableLinks.push_back({connected[u], u, cost[u]});
        } //  If the house u is connected to itself, it is added to the list of satellite houses.
        // Otherwise, it's a cable house, and the link is added to the list of cable links.


        for (auto &link: linkcost) { // This loop goes through each possible link (edge).
            if (link.v1 == u) { // Check if the first vertex (v1) of the link (edge) is equal to the current vertex (u).
                if (!inMST[link.v2] && link.w < cost[link.v2]) {
                    cost[link.v2] = link.w; // Update the cost to reach v2 to be the weight of the current link.
                    connected[link.v2] = u; // shortest path to the vertex link.v2 is from the vertex u
                }
            } else if (link.v2 == u) { // If the first vertex (v1) of the link wasn't equal to u, check if the second vertex (v2) is equal to u.
                if (!inMST[link.v1] && link.w < cost[link.v1]) {
                    cost[link.v1] = link.w; // Update the cost to reach v1 to be the weight of the current link.
                    connected[link.v1] = u; // shortest path to the vertex link.v1 is from the vertex u
                }
            }
        }
    }

    return make_pair(satelliteHouses, cableLinks);
}
