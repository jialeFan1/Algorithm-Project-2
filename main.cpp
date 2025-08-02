#include <iostream>
#include <fstream>
#include <vector>
#include "MyGraph.h"

using namespace std;
int main() {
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
    vector<Link> linkcost;
    MyGraph graph;
    ifile >> e;
    for (int i = 0; i < e; i++) {
        Link s;
        ifile >> s.v1 >> s.v2 >> s.w;
        linkcost.push_back(s);
        graph.addEdge(s.v1, s.v2, s.w);
    }


    graph.output(cout);


    auto mst = graph.MST();
    cout << "Total MST weight: " << mst.second << '\n';
    cout << "MST edges: ";
    for (auto& [u, v]: mst.first) {
        cout << u << '-' << v << ' ';
    }
    cout << '\n';

    pair<vector<int>, vector<Link> > res = Prog2(satcost, linkcost);
    cout << "Satellite Houses: ";
    for (int i = 0; i < res.first.size(); i++) {
        cout << res.first[i] << " ";
    }
    cout << " | ";
    cout << "Cable Links: ";
    for (int i = 0; i < res.second.size(); i++) {
        cout << res.second[i] << " / ";
    }
    cout << "\n";
    return 0;
}
