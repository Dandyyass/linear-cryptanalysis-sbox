// ============================================================
// S-Box Linear Approximation Table (LAT)
// Formula: LAT[a,b] = #{ x : (a*x) XOR (b*y) = 0 } - 8
// Computes ALL 256 cells fully (all 16 inputs each)
// Output: only the final LAT table
// ============================================================

#include <iostream>
#include <iomanip>
using namespace std;

// ============================================================
// S-box definition
// ============================================================
int sbox[16] = {
    0xE, 0x4, 0xD, 0x1, 0x2, 0xF, 0xB, 0x8,
    0x3, 0xA, 0x6, 0xC, 0x5, 0x9, 0x0, 0x7
};

// ============================================================
// Get bit i from number n
// ============================================================
int getBit(int n, int i) {
    return (n >> i) & 1;
}

// ============================================================
// Apply mask: XOR together all bits selected by mask
// This computes (alpha * x) or (beta * y) from your formula
// ============================================================
int applyMask(int mask, int value) {
    int result = 0;
    for (int i = 0; i < 4; i++) {
        if (getBit(mask, i) == 1) {
            result ^= getBit(value, i);
        }
    }
    return result;
}

// ============================================================
// Compute one LAT cell [alpha][beta]
// Goes through ALL 16 inputs x = 0..F
// For each x:
//   1. compute alpha*x  (left side)
//   2. compute beta*y   (right side, y = S(x))
//   3. XOR both sides
//   4. if result = 0, count it
// Returns count - 8
// ============================================================
int computeCell(int alpha, int beta) {
    int count = 0;
    for (int x = 0; x < 16; x++) {
        int y      = sbox[x];          // y = S(x)
        int alphax = applyMask(alpha, x); // alpha * x
        int betay  = applyMask(beta,  y); // beta  * y
        int xorval = alphax ^ betay;      // XOR both sides
        if (xorval == 0) count++;         // equation holds
    }
    return count - 8;
}

int main() {
    // Build full 16x16 LAT — every cell computed over all 16 inputs
    int LAT[16][16];
    for (int a = 0; a < 16; a++)
        for (int b = 0; b < 16; b++)
            LAT[a][b] = computeCell(a, b);

    // Print header
    cout << endl;
    cout << "LAT[a,b] = #{ x : (a*x) XOR (b*y) = 0 } - 8" << endl;
    cout << "Rows = input mask (alpha) | Columns = output mask (beta)" << endl;
    cout << endl;

    // Column headers
    cout << "   |";
    for (int b = 0; b < 16; b++)
        cout << setw(4) << hex << uppercase << b;
    cout << endl;
    cout << "   " << string(68, '-') << endl;

    // Table rows
    for (int a = 0; a < 16; a++) {
        cout << " " << hex << uppercase << a << " |";
        for (int b = 0; b < 16; b++)
            cout << setw(4) << dec << LAT[a][b];
        cout << endl;
    }

    // Find best
    int maxAbs = 0;
    for (int a = 1; a < 16; a++)
        for (int b = 1; b < 16; b++)
            if (abs(LAT[a][b]) > maxAbs)
                maxAbs = abs(LAT[a][b]);

    cout << endl;
    cout << "Best |LAT| = " << maxAbs
         << "  (correlation = " << maxAbs << "/8 = "
         << fixed << setprecision(3) << (double)maxAbs/8.0 << ")" << endl;

    cout << endl << "Cells achieving max:" << endl;
    for (int a = 1; a < 16; a++)
        for (int b = 1; b < 16; b++)
            if (abs(LAT[a][b]) == maxAbs)
                cout << "  LAT[" << hex << uppercase << a << ","
                     << b << "] = " << dec << LAT[a][b]
                     << "  (count = " << LAT[a][b]+8 << "/16)" << endl;

    return 0;
}