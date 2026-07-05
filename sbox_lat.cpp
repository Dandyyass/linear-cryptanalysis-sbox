// Part IV.1 - Linear Approximation Table of the S-box from Part II
#include <iostream>
#include <cstdlib>
using namespace std;

int sbox[16] = {0xE,0x4,0xD,0x1,0x2,0xF,0xB,0x8,0x3,0xA,0x6,0xC,0x5,0x9,0x0,0x7};

int parity(int x) {
    // xor of all bits of x
    int p = 0;
    while (x > 0) {
        p = p ^ (x & 1);
        x = x >> 1;
    }
    return p;
}

int main() {
    int n = 16; // sbox has 16 entries
    int best_a = 0, best_b = 0, best_corr = 0;

    cout << "LAT (values = 2*count - 16, divide by 16 for correlation):" << endl;

    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            int count = 0;
            for (int x = 0; x < n; x++) {
                if (parity(a & x) == parity(b & sbox[x])) {
                    count = count + 1;
                }
            }
            int corr = 2 * count - n;
            cout << corr << " ";

            if (a != 0 || b != 0) { // skip the trivial a=b=0 approximation
                if (abs(corr) > abs(best_corr)) {
                    best_corr = corr;
                    best_a = a;
                    best_b = b;
                }
            }
        }
        cout << endl;
    }

    cout << endl;
    cout << "best a = " << best_a << " best b = " << best_b << endl;
    cout << "correlation = " << (double)best_corr / n << endl;

    return 0;
}
