#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

template <typename T> class Stack{
    private:
        vector<T> pile;
    public:
        void push(const T & a){
            pile.push_back(a);
        }
        T pop(){
            if(!pile.empty()){
                int result = pile.back();
                pile.pop_back();
                return result;
            }
            throw runtime_error("Stack is empty");
        }
        bool empty(){return pile.empty();}
        size_t size(){return pile.size();}
        void print(){
            for (auto x : pile){
                cout << x << " ";
            }
            cout << "\n";
        }
};

template <typename T> class Queue{
    private:
        vector<T> pile;
    public:
        void enqueue(const T & a){
            pile.push_back(a);
        }
        T dequeue(){
            if(!pile.empty()){
                int result = pile.front();
                pile.erase(pile.begin());
                return result;
            }
            throw runtime_error("Stack is empty");
        }
        bool empty(){return pile.empty();}
        size_t size(){return pile.size();}
        void print(){
            for (auto x : pile){
                cout << x << " ";
            }
            cout << "\n";
        }
};

int main(){
    Stack<int> A;
    A.push(5);
    A.push(3);
    A.push(6);
    A.pop();
    A.print();

    Queue<int> B;
    B.enqueue(5);
    B.enqueue(6);
    B.enqueue(7);
    B.dequeue();
    B.print();

    return 0;
}