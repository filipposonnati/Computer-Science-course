#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>
#include <string>
#include <cstdio>
#include <fcntl.h>

using namespace std;

constexpr auto MAXN = 32;
vector<int> adj[MAXN];
bool visited[MAXN];

// Funzione che restituisce un numero casuale compreso tra a e b
int myrand(int a, int b) {
    assert(a < b);
    auto range = b - a + 1; // il tipo auto permette di definire una variabile senza specificare il tipo, che viene dedotto dal compilatore
    auto r = rand() % range;
    return a + r;
}

// Modello di Erdos-Renyi con generazione di un numero casuale di archi, ognuno di probabilità 1 / N(N + 1)
void write_graph_er(string graph_file, int N){
    auto c = N * (N - 1) / 2;

    vector<int> left;
    vector<int> right;

    for(auto i = 0; i < N; i++){
        for(auto j = i + 1; j < N; j++){
            if(myrand(0, c - 1) == 0){
                left.push_back(i);
                right.push_back(j);
            }
        }
    }

    freopen(graph_file.c_str(), "w", stdout);

    cout << N << " " << left.size() << endl;

    for (auto i = 0; i < left.size(); i++){
        cout << left[i] << " " << right[i] << endl;
    }
    
    fclose(stdout);
}

// Modello di Erdos_Renyi con generazione di M archi scelti casualmente
void write_graph_er(string graph_file, int N, int M){
    auto c = N * (N - 1) / 2;
    assert(c >= M);

    vector<tuple<int, int>> elements;

    while (elements.size() < M){
        int i = myrand(0, N - 1);
        int j = myrand(0, N - 1);
        if(i != j){
            if (i > j){
                auto tmp = i;
                i = j;
                j = tmp;
            }
            auto element = make_tuple(i, j);
            if(myrand(0, c - 1) == 0 && count(elements.begin(), elements.end(), element) == 0) elements.push_back(element);
        }
    }    

    //Write on file
    freopen(graph_file.c_str(), "w", stdout);

    cout << N << " " << elements.size() << endl;
    for (auto i = 0; i < elements.size(); i++) cout << get<0>(elements[i]) << " " << get<1>(elements[i]) << endl;
}

// Modello costruito secondo il modello di Preferential attachment
void write_graph_pa(string graph_file, int N, int k){
    int M = (N - k) * k + k;
    if (k == 2) M--;

    freopen(graph_file.c_str(), "w", stdout);
    cout << N << " " << M << endl;

    for (auto i = 0; i < k - 1; i++) cout << i << " " << i + 1 << endl;
    if (k != 2) cout << k - 1 << " " << 0 << endl;
    
    vector<int> elements;
    for (auto i = k; i < N; i++){
        while (elements.size() < k){
            int a = myrand(0, i - 1);
            if (count(elements.begin(), elements.end(), a) == 0){
                elements.push_back(a);
                cout << a << " " << i << endl;
            }
        }
        elements.clear();
    }
    fclose(stdout);
}

// Legge il file e salva il grafo
void read_graph(string graph_name){
        auto res = freopen(graph_name.c_str(), "r", stdin); // now we can use cin to read the file
        assert(res != NULL);

        int N, M;
        cin >> N >> M;
        assert(N <= MAXN);

        for(auto i = 0; i < M; i++){
            int u, v;
    	    cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        fclose(stdin);
}

int max_cc_ric(int u){
  visited[u] = true;
  int counter = 1;
  for (auto v : adj[u]){
    if (!visited[v]) {
      counter += max_cc_ric(v);
    }
  }
  return counter;
}

int max_cc(int N){
    for (auto u = 0; u < MAXN; u++) visited[u] = false;
    int max = 1;

    for (auto u = 0; u < N; u++){
        if (!visited[u]){
        int a = max_cc_ric(u);
        if(max < a) max = a;
        }
    }
    return max;
}

int main(){
    int saved_stdout = dup(STDOUT_FILENO);

    write_graph_er(10, 8);

    read_graph("graph.txt");

    fflush(stdout);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdout);
    cout << "The biggest connected component: " << max_cc(5);
    return 0;
}