#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>
using namespace std;

vector<int> graph[10];
bool visited[10];

void addEdge(int u, int v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
}

void parallelBFS(int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "BFS: ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < graph[node].size(); i++) {
            int next = graph[node][i];

            #pragma omp critical
            {
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
    }
}

void parallelDFS(int node) {
    visited[node] = true;
    cout << node << " ";

    #pragma omp parallel for
    for (int i = 0; i < graph[node].size(); i++) {
        int next = graph[node][i];

        #pragma omp critical
        {
            if (!visited[next]) {
                parallelDFS(next);
            }
        }
    }
}

int main() {
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
    addEdge(2, 5);

    parallelBFS(0);

    for (int i = 0; i < 10; i++)
        visited[i] = false;

    cout << "\nDFS: ";
    parallelDFS(0);

    return 0;
}