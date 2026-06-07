// ============================================================
// S-Box Linear Approximation Table (LAT) — C++ Implementation
// Using formula: LAT[a][b] = #{ x : (a·x) XOR (b·y) = 0 } - 8
// where x = input bits x3x2x1x0, y = S(x) = y3y2y1y0
// ============================================================

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ============================================================
// STEP 1 — Define the S-box
// ============================================================
int sbox[16] = {
    0xE, 0x4, 0xD, 0x1, 0x2, 0xF, 0xB, 0x8,
    0x3, 0xA, 0x6, 0xC, 0x5, 0x9, 0x0, 0x7
};

// ============================================================
// STEP 2 — Helper: get a single bit i from number n
// bit(5, 0) = 1  because 5 = 0101, bit 0 is 1
// bit(5, 1) = 0  because 5 = 0101, bit 1 is 0
// ============================================================
int getBit(int n, int i) {
    return (n >> i) & 1;
}

// ============================================================
// STEP 3 — Apply mask: compute (mask · value)
// This selects the bits chosen by the mask and XORs them
// Example: mask=7=0111, value=0xB=1011
//   bit0=1, bit1=1, bit2=0 → 1 XOR 1 XOR 0 = 0
// This is exactly a·x or b·y from your formula
// ============================================================
int applyMask(int mask, int value) {
    int result = 0;
    for (int i = 0; i < 4; i++) {
        if (getBit(mask, i) == 1) {       // if mask bit i is 1
            result ^= getBit(value, i);    // XOR the corresponding value bit
        }
    }
    return result;
}

// ============================================================
// STEP 4 — Convert mask number to readable equation string
// mask=7=0111 → "y2⊕y1⊕y0"
// ============================================================
string maskToEquation(int mask, char var) {
    if (mask == 0) return "0";
    string eq = "";
    string bits[4] = {
        string(1, var) + "0",
        string(1, var) + "1",
        string(1, var) + "2",
        string(1, var) + "3"
    };
    bool first = true;
    for (int i = 0; i < 4; i++) {
        if (getBit(mask, i) == 1) {
            if (!first) eq += " XOR ";
            eq += bits[i];
            first = false;
        }
    }
    return eq;
}

// ============================================================
// STEP 5 — Convert number to 4-bit binary string
// toBin4(5) = "0101"
// ============================================================
string toBin4(int n) {
    string result = "";
    for (int i = 3; i >= 0; i--) {
        result += (char)('0' + getBit(n, i));
    }
    return result;
}

// ============================================================
// STEP 6 — Print the S-box table
// ============================================================
void printSbox() {
    cout << "============================================================" << endl;
    cout << "S-BOX TABLE" << endl;
    cout << "============================================================" << endl;
    cout << left
         << setw(10) << "x (hex)"
         << setw(12) << "x (binary)"
         << setw(12) << "S(x) (hex)"
         << setw(14) << "S(x) (binary)" << endl;
    cout << string(50, '-') << endl;

    for (int x = 0; x < 16; x++) {
        cout << left
             << setw(10) << hex << uppercase << x
             << setw(12) << toBin4(x)
             << setw(12) << sbox[x]
             << setw(14) << toBin4(sbox[x]) << endl;
    }
    cout << endl;
}

// ============================================================
// STEP 7 — Compute one LAT cell with full explanation
// Shows the equation and all 16 rows
// ============================================================
int computeCell(int alpha, int beta, bool verbose) {
    int count = 0;

    if (verbose) {
        cout << "------------------------------------------------------------" << endl;
        cout << "Cell [" << hex << uppercase << alpha
             << "," << beta << "]" << endl;
        cout << "  alpha = " << alpha << " = " << toBin4(alpha)
             << "  =>  alpha*x = " << maskToEquation(alpha, 'x') << endl;
        cout << "  beta  = " << beta  << " = " << toBin4(beta)
             << "  =>  beta*y  = " << maskToEquation(beta, 'y') << endl;
        cout << "  Equation: "
             << maskToEquation(alpha, 'x')
             << " XOR "
             << maskToEquation(beta, 'y')
             << " = 0" << endl;
        cout << endl;
        cout << left
             << setw(6)  << "x"
             << setw(8)  << "S(x)"
             << setw(10) << "alpha*x"
             << setw(10) << "beta*y"
             << setw(12) << "XOR result"
             << setw(8)  << "= 0 ?" << endl;
        cout << string(52, '-') << endl;
    }

    for (int x = 0; x < 16; x++) {
        int y      = sbox[x];
        int alphax = applyMask(alpha, x);   // left side:  alpha · x
        int betay  = applyMask(beta,  y);   // right side: beta  · y
        int xorval = alphax ^ betay;        // check if XOR = 0
        bool holds = (xorval == 0);
        if (holds) count++;

        if (verbose) {
            cout << left
                 << setw(6)  << hex << uppercase << x
                 << setw(8)  << y
                 << setw(10) << alphax
                 << setw(10) << betay
                 << setw(12) << xorval
                 << setw(8)  << (holds ? "YES" : "NO") << endl;
        }
    }

    int latValue = count - 8;

    if (verbose) {
        cout << endl;
        cout << "  Count  = " << dec << count << " / 16" << endl;
        cout << "  LAT[" << hex << uppercase << alpha
             << "," << beta << "] = "
             << dec << count << " - 8 = " << latValue << endl;
        cout << "  Correlation = " << latValue
             << " / 8 = " << fixed << setprecision(3)
             << (double)latValue / 8.0 << endl;
        cout << endl;
    }

    return latValue;
}

// ============================================================
// STEP 8 — Build and print the full 16x16 LAT
// ============================================================
int LAT[16][16];

void buildAndPrintLAT() {
    // Build the table
    for (int a = 0; a < 16; a++) {
        for (int b = 0; b < 16; b++) {
            LAT[a][b] = computeCell(a, b, false); // false = no verbose output
        }
    }

    cout << "============================================================" << endl;
    cout << "FULL LINEAR APPROXIMATION TABLE (LAT)" << endl;
    cout << "LAT[a,b] = #{ x : (a*x) XOR (b*y) = 0 } - 8" << endl;
    cout << "Rows = input mask alpha, Columns = output mask beta" << endl;
    cout << "============================================================" << endl;

    // Print column headers
    cout << "    |";
    for (int b = 0; b < 16; b++) {
        cout << setw(4) << hex << uppercase << b;
    }
    cout << endl;
    cout << "    " << string(66, '-') << endl;

    // Print rows
    for (int a = 0; a < 16; a++) {
        cout << " " << hex << uppercase << a << "  |";
        for (int b = 0; b < 16; b++) {
            cout << setw(4) << dec << LAT[a][b];
        }
        cout << endl;
    }
    cout << endl;
}

// ============================================================
// STEP 9 — Find and print the best approximation
// ============================================================
void findBest() {
    cout << "============================================================" << endl;
    cout << "BEST LINEAR APPROXIMATIONS (largest |LAT| value)" << endl;
    cout << "============================================================" << endl;

    int maxAbs = 0;
    for (int a = 1; a < 16; a++)
        for (int b = 1; b < 16; b++)
            if (abs(LAT[a][b]) > maxAbs)
                maxAbs = abs(LAT[a][b]);

    cout << "Maximum |LAT| value = " << maxAbs << endl;
    cout << "Correlation = " << maxAbs << "/8 = "
         << fixed << setprecision(3) << (double)maxAbs/8.0 << endl;
    cout << endl;

    cout << left
         << setw(10) << "alpha"
         << setw(10) << "beta"
         << setw(20) << "Input eq (a*x)"
         << setw(20) << "Output eq (b*y)"
         << setw(10) << "LAT"
         << setw(12) << "Correlation" << endl;
    cout << string(80, '-') << endl;

    for (int a = 1; a < 16; a++) {
        for (int b = 1; b < 16; b++) {
            if (abs(LAT[a][b]) == maxAbs) {
                cout << left
                     << setw(10) << (to_string(a) + "=0x" + (char)(a<10?'0'+a:'A'+a-10))
                     << setw(10) << (to_string(b) + "=0x" + (char)(b<10?'0'+b:'A'+b-10))
                     << setw(20) << maskToEquation(a, 'x')
                     << setw(20) << maskToEquation(b, 'y')
                     << setw(10) << dec << LAT[a][b]
                     << setw(12) << fixed << setprecision(3)
                                 << (double)LAT[a][b]/8.0 << endl;
            }
        }
    }
    cout << endl;
}

// ============================================================
// STEP 10 — Show detailed breakdown of the best cell [1,7]
// exactly as you computed it by hand
// ============================================================
void showBestCellDetail() {
    cout << "============================================================" << endl;
    cout << "DETAILED BREAKDOWN — Cell [1,7] (your hand-computed example)" << endl;
    cout << "============================================================" << endl;
    computeCell(1, 7, true);  // true = verbose, show all rows
}

// ============================================================
// MAIN — runs all steps in order
// ============================================================
int main() {
    cout << endl;
    cout << "====================================================" << endl;
    cout << "  LINEAR CRYPTANALYSIS — S-BOX LAT COMPUTATION     " << endl;
    cout << "  Formula: LAT[a,b] = #{x:(a*x)XOR(b*y)=0} - 8    " << endl;
    cout << "====================================================" << endl;
    cout << endl;

    // Step 1: print the S-box
    printSbox();

    // Step 2: build and print the full LAT
    buildAndPrintLAT();

    // Step 3: find the best approximation
    findBest();

    // Step 4: detailed breakdown of cell [1,7]
    showBestCellDetail();

    cout << "============================================================" << endl;
    cout << "SUMMARY" << endl;
    cout << "============================================================" << endl;
    cout << "Best approximation: alpha=1, beta=7" << endl;
    cout << "Equation: x0 XOR y2 XOR y1 XOR y0 = 0" << endl;
    cout << "This holds for 14/16 inputs." << endl;
    cout << "LAT[1,7] = 6,  Correlation = 0.750" << endl;
    cout << "Bias (epsilon) = 0.750 - 0.500 = 0.250" << endl;
    cout << endl;

    return 0;
}   