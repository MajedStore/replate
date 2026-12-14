#ifndef GRAPH_CPP
#define GRAPH_CPP

#include "Models.cpp"

const int INF = 1000000000;

class Graph {
private:
    int matrix[MAX_LOCATIONS][MAX_LOCATIONS];
    Location locations[MAX_LOCATIONS];
    bool used[MAX_LOCATIONS];
    int count;

public:
    Graph() {
        count = 0;
        for (int i = 0; i < MAX_LOCATIONS; i++) {
            used[i] = false;
            for (int j = 0; j < MAX_LOCATIONS; j++) {
                matrix[i][j] = NO_EDGE;
            }
        }
    }

    bool addVertex(Location l) {
        if (l.id < 0 || l.id >= MAX_LOCATIONS || used[l.id]) {
            return false;
        }
        locations[l.id] = l;
        used[l.id] = true;
        if (l.id >= count) {
            count = l.id + 1;
        }
        return true;
    }

    bool isValidVertex(int v) {
        return v >= 0 && v < MAX_LOCATIONS && used[v];
    }

    bool addEdge(int a, int b, int meters) {
        if (!isValidVertex(a) || !isValidVertex(b) || a == b || meters <= 0) {
            return false;
        }
        matrix[a][b] = meters;
        matrix[b][a] = meters;
        return true;
    }

    bool removeEdge(int a, int b) {
        if (!isValidVertex(a) || !isValidVertex(b) || matrix[a][b] == NO_EDGE) {
            return false;
        }
        matrix[a][b] = NO_EDGE;
        matrix[b][a] = NO_EDGE;
        return true;
    }

    int getDistance(int a, int b) {
        if (!isValidVertex(a) || !isValidVertex(b)) {
            return NO_EDGE;
        }
        return matrix[a][b];
    }

    int getCount() {
        return count;
    }

    Location getLocation(int v) {
        return locations[v];
    }

    int dijkstra(int start, int end, int path[], int& length) {
        length = 0;
        if (!isValidVertex(start) || !isValidVertex(end)) {
            return -1;
        }

        int dist[MAX_LOCATIONS];
        bool visited[MAX_LOCATIONS];
        int prev[MAX_LOCATIONS];

        for (int i = 0; i < count; i++) {
            dist[i] = INF;
            visited[i] = false;
            prev[i] = -1;
        }
        dist[start] = 0;

        for (int k = 0; k < count; k++) {
            int u = -1;
            for (int i = 0; i < count; i++) {
                if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                    u = i;
                }
            }

            if (dist[u] == INF) {
                break;
            }
            visited[u] = true;

            for (int v = 0; v < count; v++) {
                if (matrix[u][v] != NO_EDGE && !visited[v]) {
                    if (dist[u] + matrix[u][v] < dist[v]) {
                        dist[v] = dist[u] + matrix[u][v];
                        prev[v] = u;
                    }
                }
            }
        }

        if (dist[end] == INF) {
            return -1;
        }

        int reversed[MAX_LOCATIONS];
        int n = 0;
        int v = end;
        while (v != -1) {
            reversed[n] = v;
            n++;
            v = prev[v];
        }
        for (int i = 0; i < n; i++) {
            path[i] = reversed[n - 1 - i];
        }
        length = n;
        return dist[end];
    }
};

#endif
