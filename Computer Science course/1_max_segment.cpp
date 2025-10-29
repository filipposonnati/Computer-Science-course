/*
Commento su più righe
*/

// Commento su una riga

#include <iostream> // Inclusione della libreria iostream, che permette di usare cin e cout
#include <cassert> // Inclusione della libreria cassert, che permette di usare la funzione assert
#include <vector> // Inclusione della libreria vector, che permette di usare i vettori
#include <algorithm> // Inclusione della libreria algorithm, che permette di usare la funzione sort

// Dichiarazione di utilizzo dello standard namespace, che permette di usare cin e cout senza scrivere std::cin e std::cout
using namespace std;

/*
int myrand(int a, int b) { // Funzione che restituisce un numero casuale compreso tra a e b
    return a + rand() % (b - a + 1);
}
*/

int myrand(int a, int b) { // Funzione che restituisce un numero casuale compreso tra a e b
    assert(a < b); // Controllo che a sia minore o uguale a b
    auto range = b - a + 1; // Calcolo dell'ampiezza dell'intervallo
    // il tipo auto permette di definire una variabile senza specificare il tipo, che viene dedotto dal compilatore

    auto r = rand() % range; // Calcolo di un numero casuale compreso tra 0 e range - 1
    return a + r; // Restituzione del numero casuale compreso tra a e b
}

int segMax(vector<int> A){
    int gap =  A[0];
    int max = A[0];
    
    for (int i = 1; i < A.size(); i++){
        if (A[i] > 0 && gap < 0)
            gap = A[i];
        else 
            gap += A[i];
        
        if (max < A[i]) max = A[i]; //per gestire il caso in cui tutti i numeri sono negativi
        if (max < gap) max = gap;
        //printf("element: %d, max: %d, gap: %d, \n", A[i], max, gap);
    }
    return max;
}


int main() {
    vector<int> A; // Dichiarazione di un vettore di interi, inizialmente vuoto
    auto maxA = 32;
    
    cout << "Inserisci il numero di elementi del vettore: "; // Stampa a video della richiesta di inserimento del numero di elementi del vettore
    cin >> maxA; // Lettura da tastiera del numero di elementi del vettore

    srand(time(NULL)); // Inizializzazione del generatore di numeri casuali

    for (auto i = 0; i < maxA; i++) { // Ciclo per l'inserimento di maxA numeri casuali nel vettore A
        A.push_back(myrand(-20, 20)); // Inserimento di un numero casuale compreso tra 1 e 100 nel vettore A
        // push_back aggiunge un elemento in coda al vettore
    }

    for (auto x: A) cout << x << " "; // Stampa a video del vettore A
    cout << endl; // Stampa a video di un carattere di nuova riga

    printf("%d\n", segMax(A));

    sort(A.begin(), A.end()); // Ordinamento del vettore A

    for (auto x: A) cout << x << " "; // Stampa a video del vettore A
}