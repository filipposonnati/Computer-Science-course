#include <iostream>
#include <vector>

using namespace std;

struct tree_node{
    char key; 
    struct tree_node *left; // pointer to left child
    struct tree_node *right; // pointer to right child
};

struct tree_node * construct(vector<char> & S, int begin, int end){ // & allows the modification of A
    if(begin >= end)
        return NULL;
    auto middle = (begin + end) / 2;
    auto tmp = new struct tree_node;
    tmp->key = S[middle];
    tmp->left = construct(S, begin, middle);
    tmp->right = construct(S, middle + 1, end);
    return tmp;
};

void print_tree(struct tree_node *A){
    if(A != NULL){
        print_tree(A->left);
        cout << A->key;
        print_tree(A->right);
    }
}

int main(){
    vector<char> input = {'E', 'S', 'A', 'M', 'I'};

    for(auto x : input)
        cout << x;
    cout << endl;

    auto root = construct(input, 0, input.size());

    cout << root->key << endl;

    print_tree(root);
    cout << endl;



    // New part of the code
     char lettere[9] = {'C', 'O', 'M', 'P', 'U', 'T', 'E', 'R', 'S'}; // area di memoria statica

    cout << lettere << endl;
    cout << lettere[0] << endl;
    cout << *(lettere + 3) << endl;

    cout << std::hex << reinterpret_cast<uintptr_t>(&lettere) << endl;

    // make a copy of the vector
    auto lettere_2 = new char[9];

    for  (int i = 0; i < 9; i++) {
        lettere_2[i] = lettere[i];
    }

    cout << std::hex << reinterpret_cast<uintptr_t>(&lettere_2) << endl;

    // make another copy of the vector
    char * lettere_3 = new char[9];

    cout << std::hex << reinterpret_cast<uintptr_t>(&lettere_3) << endl;
}
