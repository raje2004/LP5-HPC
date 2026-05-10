#include <iostream>
#include <vector>
#include <stack>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

// Generate Random Graph
void generateGraph(vector<vector<int>>& adjList, int nodes) {

    for (int i = 0; i < nodes; i++) {

        for (int j = i + 1; j < nodes; j++) {

            // Random edge
            if (rand() % 2) {

                adjList[i].push_back(j);
                adjList[j].push_back(i);
            }
        }
    }
}

// Sequential DFS
void dfsSequential(const vector<vector<int>>& adjList, int start) {

    vector<bool> visited(adjList.size(), false);

    stack<int> s;

    s.push(start);

    visited[start] = true;

    cout << "\nSequential DFS Traversal: ";

    while (!s.empty()) {

        int node = s.top();
        s.pop();

        cout << node << " ";

        for (int neighbor : adjList[node]) {

            if (!visited[neighbor]) {

                visited[neighbor] = true;
                s.push(neighbor);
            }
        }
    }

    cout << endl;
}

// Parallel DFS using OpenMP
void dfsParallel(const vector<vector<int>>& adjList, int start) {

    vector<bool> visited(adjList.size(), false);

    stack<int> s;

    s.push(start);

    visited[start] = true;

    cout << "\nParallel DFS Traversal: ";

    while (!s.empty()) {

        int node = s.top();
        s.pop();

        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < adjList[node].size(); i++) {

            int neighbor = adjList[node][i];

            #pragma omp critical
            {
                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    s.push(neighbor);
                }
            }
        }
    }

    cout << endl;
}

int main() {

    int nodes;

    cout << "Enter number of nodes: ";
    cin >> nodes;

    vector<vector<int>> adjList(nodes);

    generateGraph(adjList, nodes);

    // Sequential DFS
    auto start = high_resolution_clock::now();

    dfsSequential(adjList, 0);

    auto end = high_resolution_clock::now();

    auto duration =
        duration_cast<microseconds>(end - start);

    cout << "\nSequential DFS Time: "
         << duration.count()
         << " microseconds\n";

    // Parallel DFS
    start = high_resolution_clock::now();

    dfsParallel(adjList, 0);

    end = high_resolution_clock::now();

    duration =
        duration_cast<microseconds>(end - start);

    cout << "\nParallel DFS Time: "
         << duration.count()
         << " microseconds\n";

    return 0;
}