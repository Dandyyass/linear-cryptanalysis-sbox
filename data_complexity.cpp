// Part IV.2 - data complexity for Question 8
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int half_bits = 8; // each Feistel half is 8 bits

    double epsilon = pow(2.0, -half_bits / 2.0); // expected correlation of a random function
    cout << "epsilon = " << epsilon << endl;

    double N = 1 / (epsilon * epsilon);
    cout << "data complexity N = " << N << endl;

    // sanity check with a few other block sizes
    int sizes[4] = {4, 8, 16, 32};
    for (int i = 0; i < 4; i++) {
        int hb = sizes[i];
        double eps = pow(2.0, -hb / 2.0);
        double n = 1 / (eps * eps);
        cout << "half_bits = " << hb << " -> N = " << n << endl;
    }

    return 0;
}
