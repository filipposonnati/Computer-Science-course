#include <iostream>
#include <vector>

using namespace std;

/*
struct{
    int key; 
    struct tree_node *left; // pointer to left child
    struct tree_node *right; // pointer to right child
} tree_node;
*/

typedef struct t_node{
    int key;
    struct t_node *left;
    struct t_node *right;
} node;

node * buildTree(vector<int> & S, int begin, int end){
    if(begin >= end) return NULL;
    auto middle = (begin + end) / 2;
    auto tmp = new node;
    tmp->key = S[middle];
    tmp->left = buildTree(S, begin, middle);
    tmp->right = buildTree(S, middle + 1, end);
    return tmp;
}

node * search(node * root, int key){
    if(root == NULL) return NULL;
    if(root->key == key) return root;
    if(root->key < key) return search(root->right, key);
    return search(root->left, key);
}

node * insert(node * root, int key){ // it will give back the same tree with a new element
    if(root == NULL) {
        auto tmp = new node;
        tmp->key = key;
        tmp->left = NULL;
        tmp->right = NULL;
        return tmp;
    }
    else if(root->key == key) return root;
    else if(root->key < key) root->right = insert(root->right, key);
    else root->left = insert(root->left, key);
    return root;
}

void print_tree(node *A){
    if(A != NULL){
        print_tree(A->left);
        cout << A->key << " ";
        print_tree(A->right);
    }
}

int main(){
    vector<int> input = {2, 5, 7, 8, 10, 11, 15, 18, 20, 23, 35, 41, 52, 67};

    for(auto x : input)
        cout << x << " ";
    cout << endl;

    auto root = buildTree(input, 0, input.size());

    print_tree(root);
    cout << endl;

    cout << root->right->left->key << endl;

    auto found = search(root, 10);
    cout << found->key << endl;

    print_tree(insert(root, 9));
    cout << endl;

    // the tree is permanently modified
    print_tree(root);
    cout << endl;
}