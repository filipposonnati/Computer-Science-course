#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> insertion_sort(vector<int> A) { // ordinamento delle carte
    for (auto i = 1; i < size(A); i++) {
        auto element = A[i];

        auto j = i - 1;

        while (j >= 0 && element < A[j]){
            A[j + 1] = A[j];
            j--;
        }
        A[j + 1] = element;
    }
    return A;
}

vector<int> merge(vector<int> A, vector<int> B){
    vector<int> C;

    auto j = 0;
    auto k = 0;

    for (auto i = 0; i < size(A) + size(B); i++){
        if((j < size(A) && A[j] < B[k]) || k >= size(B)){
            C.push_back(A[j]);
            j++;
        }
        else if ((k < size(B) && A[j] >= B[k]) || j >= size(A)){
            C.push_back(B[k]);
            k++;
        }
    }
    return C;
}

vector<int> merge_sort(vector<int> A){
    if (size(A) == 1) return A;
    vector<int> B = {A.begin(), A.begin() + (size(A) / 2)};
    vector<int> C = {A.begin() + size(A) / 2, A.end()};

    return merge(merge_sort(B), merge_sort(C));
}

int main() {
    vector<int> A; // Dichiarazione di un vettore di interi, inizialmente vuoto
    auto maxA = 32;
    
    cout << "Inserisci il numero di elementi del vettore: "; // Stampa a video della richiesta di inserimento del numero di elementi del vettore
    cin >> maxA; // Lettura da tastiera del numero di elementi del vettore

    srand(time(NULL)); // Inizializzazione del generatore di numeri casuali

    for (auto i = 0; i < maxA; i++) { // Ciclo per l'inserimento di maxA numeri casuali nel vettore A
        A.push_back(rand() % 20); // Inserimento di un numero casuale compreso tra 1 e 100 nel vettore A
        // push_back aggiunge un elemento in coda al vettore
    }

    for (auto x: A) cout << x << " "; // Stampa a video del vettore A
    cout << endl; // Stampa a video di un carattere di nuova riga

    A = merge_sort(A); // Ordinamento del vettore A

    for (auto x: A) cout << x << " "; // Stampa a video del vettore A
}