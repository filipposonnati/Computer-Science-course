#include <iostream>
#include <vector>
#include <cassert>

using namespace std;

constexpr auto MAXN = 32;
vector<int> adj[MAXN];

int N, M;

void read_graph(){
    auto res = freopen("input.txt", "r", stdin); // now we can use cin to read the file

    if (res != NULL){
        cin >> N >> M;
        assert(N <= MAXN);
        for(auto i = 0; i < M; i++){
            int u, v;
			      cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }
    fclose(stdin);
}

void print_graph(){
    for(auto u = 0; u < N; u++){
        cout << u << "\t: ";
        for (auto v : adj[u])
    		cout << v << " ";
    cout << endl;
    }
}

bool visited[MAXN];

void DFS_ric(int u){
  visited[u] = true;
  for (auto v : adj[u]){
    if (!visited[v]) {
      cout << "(" << u << "," << v << ") ";
      DFS_ric(v);
    }
  }
}

void DFS(int s){
  // mark all vertices as not visited
  for (auto u = 0; u < MAXN; u++) visited[u] = false;

  cout << "DFS trees: " << endl;
  for (auto u = 0; u < N; u++){
    if (!visited[u]){
      cout << "Tree rooted at " << u << ": ";
      DFS_ric(u);
      cout << endl;
    }
  }
}

bool DFS_if_cycle(int u, int parent){
  visited[u] = true;
  bool result = false;
  for (auto v : adj[u]){
    if (!visited[v]) result = result || DFS_if_cycle(v, u);
    else if (v != parent) return true;
  }
  return result;
}

bool if_cicle(int begin){
  for (auto u = 0; u < N; u++) visited[u] = false;
  return DFS_if_cycle(begin, begin);
}

int main(){
  read_graph();

  cout << "Graph: " << endl;
	print_graph();

	DFS(0);

  cout << "Graph has cycle: " << if_cicle(0) << endl;

  return 0;
}