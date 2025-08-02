#include <iostream>
#include <fstream>
#include <vector>
#include "MyGraph.h"
#include <chrono>

int main() {
    auto start = std::chrono::high_resolution_clock::now(); // start timer

    ifstream ifile("../test2_1.txt");
    int n;
    vector<float> satcost;
    ifile >> n;
    satcost.push_back(0.0);
    for (int i = 0; i < n; i++) {
        float q;
        ifile >> q;
        satcost.push_back(q);
    }
    int e;
    vector<Link> l;
    ifile >> e;
    for (int i = 0; i < e; i++) {
        Link s;
        ifile >> s.v1 >> s.v2 >> s.w;
        l.push_back(s);
    }
    pair<vector<int>, vector<Link> > res = Prog2(satcost, l);
    for (int i = 0; i < res.first.size(); i++) {
        cout << res.first[i] << " ";
    }
    cout << " | ";
    for (int i = 0; i < res.second.size(); i++) {
        cout << res.second[i] << " / ";
    }
    cout << "\n";

    auto end = std::chrono::high_resolution_clock::now(); // end timer
    std::chrono::duration<double> diff = end-start; // compute difference
    std::cout << "Time to execute: " << diff.count() << " s\n"; // print the time to execute

    return 0;
}
