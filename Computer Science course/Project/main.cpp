#include <iostream>
#include <vector>
#include <cassert>
#include <sstream>
#include <map>
#include <string>
#include <tuple>
#include <string>
#include <chrono>
#include <algorithm>
#include <set>
#include <unordered_set>

using namespace std::chrono;
using namespace std;

map<int, string> labels; // the labels are the DNA sequences of the nodes
map<int, vector<int>> adj; // the adjacency list of the graph
set<int> useless; // useless nodes are the ones that do not lead to the end node
string path; // the path is the current DNA sequence we are visiting
const string CODE = "CCAAAGG";
const string file_name = "DRB1.gfa";
int counter = 0; // counter of the paths completed

// Rabin-Karp algorithm
const int p = 31;
const int m = 1e9 + 9;
vector<long long> p_pow;
long long h_CODE = -1;
vector<long long> h; // the hashes of the path

// Loops detection variables
set<int> visited;
set<int> recursion_stack;
set<pair<int, int>> back_edges;

void read_graph(){
    auto res = freopen(file_name.c_str(), "r", stdin); // now we can use cin to read the file
    assert(res != NULL); // check if the file is opened correctly

    string line, keyword, sign_1, sign_2, index;
    int n_1, n_2;

    while (getline(cin, line, '\n')){ // read the file line by line
		std::istringstream line_stream(line); // trasform the line in a stream

		getline(line_stream, keyword, '\t'); // read the first word of the line

		switch (keyword[0]){ // check the first letter of the line
			case 'S':
			getline(line_stream, index, '\t');
			getline(line_stream, keyword, '\t');
			labels.insert({stoi(index), keyword});
			break;
			
			case 'L':
			getline(line_stream, index, '\t');
			getline(line_stream, sign_1, '\t');
			getline(line_stream, keyword, '\t');
			getline(line_stream, sign_2, '\t');
			n_1 = stoi(index);
			n_2 = stoi(keyword);
			if (sign_1 == "-") n_1 *= -1;
			if (sign_2 == "-") n_2 *= -1;

			if(adj.count(n_1) == 0){ // if the node is not in the adjacency list, add it
				vector<int> v;
				v.push_back({n_2});
				adj.insert({n_1, v});
			}
			else adj[n_1].push_back(n_2);
			break;
			
			default:
			break;
		}
    }
    fclose(stdin);
}

string get_dna(string code, bool not_reversed){
	if(not_reversed) return code; // returns the DNA sequence given in input if not_reversed is true
	string dual = ""; // otherwise it returns the complementary DNA sequence of the input string
	for (auto i = code.length() - 1; i > -1; i--){
		switch (code[i]){
		case 'A':
		dual += 'T';
		break;
		
		case 'T':
		dual += 'A';
		break;

		case 'C':
		dual += 'G';
		break;

		case 'G':
		dual += 'C';
		break;
		
		default:
		break;
		}
	}
	return dual;
}

void print() {
    for (const auto node : adj) {
        cout << "Node " << node.first << ": ";
        for (int v : node.second) {
            cout << v << " ";
        }
        cout << endl;
    }
}

vector<int> rabin_karp(int repetitions) { // repetitions is the length of the last string added
    int C = CODE.size(), P = path.size();
 
    // precompute all powers of p needed
    if(p_pow.size() == 0) p_pow.push_back(1);
    for (int i = p_pow.size(); i < max(path.length(), CODE.length()); i++) 
      	p_pow.push_back((p_pow[i-1] * p) % m);

    // compute the hash of the pattern
    if(h_CODE == -1){
		h_CODE = 0;
		for (int i = 0; i < CODE.length(); i++) 
			h_CODE = (h_CODE + CODE[i] * p_pow[i]) % m;
    }

    // compute the hashes needed
    if(h.size() == 0) h.push_back(0);
    for (int i = h.size() - 1; i < P; i++) h.push_back((h[i] + path[i] * p_pow[i]) % m);

    // find all occurrences after the last string was added
    vector<int> occurrences;
    //cout << "Loops " << min(P - C + 1, repetitions) << endl;
    for (int i = max(C - 1, P - repetitions); i < P; i++) { // i is the ending index of the string
		/* 
		for loops = min(P - C + 1, repetitions), max is used to avoid out of range
		P = 5, C = 3, repetitions = 4 example of case 1
		*/
		long long cur_h = ((h[i + 1] - h[i - C + 1] + m) % m);
		//cout << "Hash of " << path.substr(i - C + 1, C) << " is " << cur_h << endl;
		if (cur_h == h_CODE * p_pow[i - C + 1] % m){
			occurrences.push_back(i - C + 1);
			//cout << "Found at " << i - C + 1 << endl;
		}
    }
    return occurrences;
}

bool search_ric(int current, int end){
	// add the DNA sequence of the current node to the path
	path += get_dna(labels[abs(current)], current > 0);

	// look for the DNA sequence in the current path after the last string was added
	if(rabin_karp(labels[abs(current)].length()).size() != 0){
		cout << "Found " << rabin_karp(labels[abs(current)].length()).size() << endl;
		cout << path.substr(0, path.length() - get_dna(labels[abs(current)], current > 0).length()) << "    ";
		cout << get_dna(labels[abs(current)], current > 0) << "\n\n";
	}

	if(current == end){
		counter++;
		if (counter < 42){ // print only the first 42 paths completed
			cout << "Complete path " << counter << endl;
			cout << path << "\n\n";
		}
		//cout << counter << endl;
		path.erase(path.length() - labels[abs(current)].length());
		h.erase(h.end() - labels[abs(current)].length(), h.end());
		return true; // of course the end is useful
	}

	if(adj.count(current) == 0){ // this node has no children, no more visits
		path.erase(path.length() - labels[abs(current)].length());
		h.erase(h.end() - labels[abs(current)].length(), h.end());
		useless.insert(current);
		return false;
	}

	bool useful = false; // dummy variable to check if the current node is useful
	for(int v : adj[current]){
		if(useless.find(v) == useless.end()){
			//cout << current << " -> " << v << endl;
			useful |= search_ric(v, end); // if one of the children is useful, the parent is useful
			//cout << "   <- " << v << endl;
		}
		//else cout << current << ": " << v << " is useless" << endl;
	}
	if(!useful) useless.insert(current);
	path.erase(path.length() - labels[abs(current)].length()); // remove the DNA sequence of the current node
	h.erase(h.end() - labels[abs(current)].length(), h.end()); // remove the hash of the current node
	return useful;
}

void search(int start, int end){
	if(labels.count(abs(start)) && labels.count(abs(end))) // check if the start and end nodes are in the graph
		search_ric(start, end);
	else cout << "Start or end not found" << endl;
}

void dfs(int current) {
    // method to detect back edges in the graph
    visited.insert(current); // visited set represents the nodes already visited
    recursion_stack.insert(current); // recursion stack represents the nodes in the current path
    for (int v : adj[current]) {
        if (recursion_stack.find(v) != recursion_stack.end()){ // if the node is in the recursion stack, it is a back edge
			back_edges.insert({current, v});
			//cout << "Back edge " << current << " -> " << v << endl;
        } else if (visited.find(v) == visited.end()){ // if the node is not visited, visit it
			//cout << current << " -> " << v << endl;
			dfs(v);
			//cout << "   <- " << v << endl;
        }
    }
    recursion_stack.erase(current);
}

void remove_backedges(int start){
    // method to remove back edges from the graph
    dfs(start);

    for (auto edge : back_edges) {
        int u = edge.first;
        int v = edge.second;
        auto it = find(adj[u].begin(), adj[u].end(), v);
        if (it != adj[u].end()) {
            adj[u].erase(it);
            cout << "Removed " << u << " -> " << v << endl;
        }
    }
}

int main(){
  cout << "Start reading" << endl;
  auto start = high_resolution_clock::now();
  read_graph();
  auto stop = high_resolution_clock::now();
  cout << "Graph read in " << duration_cast<microseconds>(stop - start).count() << " microseconds\n\n";

  cout << "Start back-edges removal" << endl;
  start = high_resolution_clock::now();
  remove_backedges(11);
  stop = high_resolution_clock::now();
  cout << "Removal finished in " << duration_cast<microseconds>(stop - start).count() << " microseconds\n\n";

  cout << "Start search" << endl;
  start = high_resolution_clock::now();
  search(11, 17);
  stop = high_resolution_clock::now();
  cout << "Search executed in " << duration_cast<microseconds>(stop - start).count() << " microseconds\n";

  cout << "Paths completed: " << counter << endl;

  return 0;
}