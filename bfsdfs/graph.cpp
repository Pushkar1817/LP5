#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace chrono;

class Graph {

private:
    int v, e;
    vector<vector<int>> adjList;

public:

    Graph(int v, int e) {

        this->v = v;
        this->e = e;

        adjList.resize(v);

        if (e > 0) {

            cout << "Enter edges (u v):\n";

            for (int i = 0; i < e; i++) {

                int u, vv;
                cin >> u >> vv;

                adjList[u].push_back(vv);
                adjList[vv].push_back(u);
            }
        }
    }

    //                  SEQUENTIAL BFS

    void sequentialBFS(int start) {

        queue<int> q;

        vector<int> visited(v, 0);

        visited[start] = 1;

        q.push(start);

        cout << "\nSequential BFS : ";

        while (!q.empty()) {

            int curr = q.front();
            q.pop();

            cout << curr << " ";

            for (auto node : adjList[curr]) {

                if (!visited[node]) {

                    visited[node] = 1;
                    q.push(node);
                }
            }
        }

        cout << endl;
    }

    //                  PARALLEL BFS

    void parallelBFS(int start) {

        queue<int> q;

        vector<int> visited(v, 0);

        visited[start] = 1;

        q.push(start);

        cout << "\nParallel BFS : ";

        while (!q.empty()) {

            int size = q.size();

            #pragma omp parallel for
            for (int i = 0; i < size; i++) {

                int node = -1;

                #pragma omp critical
                {
                    if (!q.empty()) {

                        node = q.front();
                        q.pop();

                        cout << node << " ";
                    }
                }

                if (node != -1) {

                    for (int j = 0; j < adjList[node].size(); j++) {

                        int neighbor = adjList[node][j];

                        bool shouldPush = false;

                        #pragma omp critical
                        {
                            if (!visited[neighbor]) {

                                visited[neighbor] = 1;
                                shouldPush = true;
                            }
                        }

                        if (shouldPush) {

                            #pragma omp critical
                            {
                                q.push(neighbor);
                            }
                        }
                    }
                }
            }
        }

        cout << endl;
    }

    //                  SEQUENTIAL DFS

    void seqDFSUtil(vector<int>& visited, int curr) {

        cout << curr << " ";

        visited[curr] = 1;

        for (auto node : adjList[curr]) {

            if (!visited[node]) {

                seqDFSUtil(visited, node);
            }
        }
    }

    void sequentialDFS(int start) {

        vector<int> visited(v, 0);

        cout << "\nSequential DFS : ";

        seqDFSUtil(visited, start);

        cout << endl;
    }

    //                  PARALLEL DFS

    void parDFSUtil(vector<int>& visited, int curr) {

        bool alreadyVisited = false;

        #pragma omp critical
        {
            if (visited[curr]) {

                alreadyVisited = true;
            }
            else {

                visited[curr] = 1;

                cout << curr << " ";
            }
        }

        if (alreadyVisited)
            return;

        #pragma omp parallel for
        for (int i = 0; i < adjList[curr].size(); i++) {

            int neighbor = adjList[curr][i];

            if (!visited[neighbor]) {

                parDFSUtil(visited, neighbor);
            }
        }
    }

    void parallelDFS(int start) {

        vector<int> visited(v, 0);

        cout << "\nParallel DFS : ";

        parDFSUtil(visited, start);

        cout << endl;
    }
};

int main() {

    int v, e;

    cout << "Enter Number of vertices : ";
    cin >> v;

    cout << "Enter Number of edges : ";
    cin >> e;

    Graph g(v, e);

    int start;

    cout << "Enter start vertex : ";
    cin >> start;

    //                    BFS TIMING

    auto seq_bfs_st = high_resolution_clock::now();

    g.sequentialBFS(start);

    auto seq_bfs_ed = high_resolution_clock::now();

    auto par_bfs_st = high_resolution_clock::now();

    g.parallelBFS(start);

    auto par_bfs_ed = high_resolution_clock::now();

    //                    DFS TIMING

    auto seq_dfs_st = high_resolution_clock::now();

    g.sequentialDFS(start);

    auto seq_dfs_ed = high_resolution_clock::now();

    auto par_dfs_st = high_resolution_clock::now();

    g.parallelDFS(start);

    auto par_dfs_ed = high_resolution_clock::now();

    //                  OUTPUT

    cout << "\n===== Execution Time Comparison =====\n";

    cout << "\nSequential BFS Time : "
         << duration_cast<microseconds>(
                seq_bfs_ed - seq_bfs_st).count()
         << " microseconds";

    cout << "\nParallel BFS Time   : "
         << duration_cast<microseconds>(
                par_bfs_ed - par_bfs_st).count()
         << " microseconds";

    cout << "\nSequential DFS Time : "
         << duration_cast<microseconds>(
                seq_dfs_ed - seq_dfs_st).count()
         << " microseconds";

    cout << "\nParallel DFS Time   : "
         << duration_cast<microseconds>(
                par_dfs_ed - par_dfs_st).count()
         << " microseconds";

    cout << endl;

    return 0;
}


// g++ -fopenmp graph.cpp -o graph
// ./graph