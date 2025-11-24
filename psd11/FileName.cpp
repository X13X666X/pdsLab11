#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int INF = 1000000000;

int** createMatrix(int n) {
    int** M = new int* [n];
    for (int i = 0; i < n; i++) {
        M[i] = new int[n];
        for (int j = 0; j < n; j++)
            M[i][j] = INF;
    }
    return M;
}

void loadGraph(int** W, const string& filename, int& n, int& m) {
    ifstream fin(filename);
    fin >> n >> m;
    for (int i = 0; i < n; i++)
        W[i][i] = 0;
    for (int i = 0; i < m; i++) {
        int v, u, w;
        fin >> v >> u >> w;
        W[v - 1][u - 1] = w;
    }
    fin.close();
}

void floyd(int** D, int** Next, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (D[i][j] != INF)
                Next[i][j] = j;

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (D[i][k] < INF && D[k][j] < INF)
                    if (D[i][j] > D[i][k] + D[k][j]) {
                        D[i][j] = D[i][k] + D[k][j];
                        Next[i][j] = Next[i][k];
                    }
}

void printMatrix(int** D, int n) {
    cout << "\nDistance matrix:\n\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (D[i][j] >= INF / 2) cout << setw(4) << "∞";
            else cout << setw(4) << D[i][j];
        }
        cout << "\n";
    }
}

void reconstructPath(int u, int v, int** Next) {
    if (Next[u][v] == -1) {
        cout << "No path\n";
        return;
    }
    cout << "Path: " << u + 1;
    while (u != v) {
        u = Next[u][v];
        cout << " -> " << u + 1;
    }
    cout << "\n";
}

int main() {
    string inputFile;
    cout << "Enter input filename: ";
    cin >> inputFile;

    int n, m;
    int** W = createMatrix(100);
    loadGraph(W, inputFile, n, m);

    int** D = createMatrix(n);
    int** Next = createMatrix(n);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            D[i][j] = W[i][j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            Next[i][j] = -1;

    floyd(D, Next, n);

    printMatrix(D, n);

    int a, b;
    cout << "\nEnter start vertex: ";
    cin >> a;
    cout << "Enter end vertex: ";
    cin >> b;

    reconstructPath(a - 1, b - 1, Next);

    for (int i = 0; i < n; i++) delete[] W[i];
    delete[] W;
    for (int i = 0; i < n; i++) delete[] D[i];
    delete[] D;
    for (int i = 0; i < n; i++) delete[] Next[i];
    delete[] Next;

    return 0;
}
