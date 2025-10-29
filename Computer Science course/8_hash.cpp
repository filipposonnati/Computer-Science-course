#include <iostream>
#include <time.h>
#include <cstdint>

using namespace std;

class UniversalHash{
    public:
        uint64_t m;
        uint64_t p;
        uint64_t a, b;
    
        UniversalHash(uint64_t mm){
            srand(time(NULL));
            m = mm;
            p = getPrime(m);
        }

        void randomChoice(){
            b = rand() % p;
            a = 1 + rand() % (p - 1);
        }

        uint64_t hash(uint64_t x){
            return (a * x + b) % m % p;
        }

    private:
        bool isPrime(uint64_t x){
            uint64_t sqrtx;
            if(x <= 3) sqrtx = 1;
            else {
                sqrtx = 2;
                while ((sqrtx + 1) * (sqrtx + 1) < x) sqrtx++;      
            }
            for (uint64_t i = 2; i <= sqrtx; i++)
                if (x % i == 0) return false;
            return true;
        }

        uint64_t getPrime(uint64_t m){
            for (uint64_t p = 2 * m - 1; p > m; p--)
                if(isPrime(p)) return p;
            return 2;
        }
};

int main(){
    UniversalHash h(64);
    h.randomChoice();

    cout << "m: " << h.m << " p: " << h.p << endl;
    cout << "a: " << h.a << " b: " << h.b << endl;

    for (auto i = 0; i < 32; i++){
        cout << h.hash(i) << " ";
    }
    cout << endl;
}