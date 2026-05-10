#include <iostream>
#include <vector>
#include <queue>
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

// Sequential BFS
void bfsSequential(const vector<vector<int>>& adjList, int start) {

    vector<bool> visited(adjList.size(), false);

    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "\nSequential BFS Traversal: ";

    while (!q.empty()) {

        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int neighbor : adjList[node]) {

            if (!visited[neighbor]) {

                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }

    cout << endl;
}

// Parallel BFS using OpenMP
void bfsParallel(const vector<vector<int>>& adjList, int start) {

    vector<bool> visited(adjList.size(), false);

    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "\nParallel BFS Traversal: ";

    while (!q.empty()) {

        int node = q.front();
        q.pop();

        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < adjList[node].size(); i++) {

            int neighbor = adjList[node][i];

            #pragma omp critical
            {
                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    q.push(neighbor);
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

    // Sequential BFS
    auto start = high_resolution_clock::now();

    bfsSequential(adjList, 0);

    auto end = high_resolution_clock::now();

    auto duration =
        duration_cast<microseconds>(end - start);

    cout << "\nSequential BFS Time: "
         << duration.count()
         << " microseconds\n";

    // Parallel BFS
    start = high_resolution_clock::now();

    bfsParallel(adjList, 0);

    end = high_resolution_clock::now();

    duration =
        duration_cast<microseconds>(end - start);

    cout << "\nParallel BFS Time: "
         << duration.count()
         << " microseconds\n";

    return 0;
}