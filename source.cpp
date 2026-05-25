#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <iomanip>
#include <map>
#include <algorithm>
using namespace std;

struct Edge {
    int from, to;
    double weight;
};

int main() {
    int n, m;
    while (cin >> n >> m) {
        vector<string> node_identifiers(n);
        map<string, int> identifier_to_index;

        for (int i = 0; i < n; ++i) {
            cin >> node_identifiers[i];
            identifier_to_index[node_identifiers[i]] = i;
        }

        vector<Edge> edges;
        for (int i = 0; i < m; ++i) {
            int u_index, v_index;
            double r;
            cin >> u_index >> v_index >> r;
            edges.push_back({u_index - 1, v_index - 1, -log(r)});
        }

        vector<double> dist(n, 0.0);
        vector<int> parent(n, -1);

        int negative_cycle_node = -1;
        for (int i = 0; i < n; ++i) {
            negative_cycle_node = -1;
            for (const auto& edge : edges) {
                if (dist[edge.from] + edge.weight < dist[edge.to]) {
                    dist[edge.to] = dist[edge.from] + edge.weight;
                    parent[edge.to] = edge.from;
                    negative_cycle_node = edge.to;
                }
            }
        }

        if (negative_cycle_node == -1) {
            cout << "No negative cycle" << endl;
            continue;
        }

        int curr = negative_cycle_node;
        for (int i = 0; i < n; ++i)
            curr = parent[curr];

        vector<int> cycle;
        for (int v = curr;; v = parent[v]) {
            cycle.push_back(v);
            if (v == curr && cycle.size() > 1) break;
        }
        reverse(cycle.begin(), cycle.end());

        cout << cycle.size() << endl;
        for (int v : cycle)
            cout << v + 1 << " ";
        cout << endl;
    }

    return 0;
}
