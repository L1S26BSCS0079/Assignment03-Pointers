/*
 * Name       : Muhammad Harmain
 * Reg No     : L1F24BSCS0079
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
 */

#include <iostream>
#include <fstream>
using namespace std;

// moving pointer, no [ ]
int windowSum(const int* start, int len);

// first..last inclusive, no [ ]
const int* highest(const int* first, const int* last);

int main() {
    ifstream inFile("prices.txt");
    if (!inFile.is_open()) {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w;
    if (!(inFile >> w) || w <= 0) {
        cout << "Invalid window size!" << endl;
        return 0;
    }

    const int MAX_PRICES = 60;
    int prices[MAX_PRICES];
    int n = 0;
    int value;

    while (n < MAX_PRICES && (inFile >> value)) {
        prices[n] = value;
        n++;
    }
    inFile.close();

    if (n < w) {
        cout << "Not enough prices!" << endl;
        return 0;
    }

    ofstream outFile("windows.txt");
    int numWindows = n - w + 1;
    int bestSum = 0;
    int bestStartIdx = 0;

    for (int k = 0; k < numWindows; k++) {
        int sum = windowSum(prices + k, w);
        int dayStart = k + 1;
        int dayEnd = k + w;
        outFile << "Days " << dayStart << "-" << dayEnd << ": " << sum << endl;

        if (k == 0 || sum > bestSum) {
            bestSum = sum;
            bestStartIdx = k;
        }
    }
    outFile.close();

    const int* maxPtr = highest(prices, prices + n - 1);
    int bestDay = static_cast<int>(maxPtr - prices) + 1;
    double avg = static_cast<double>(bestSum) / w;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;
    cout << "Best window: days " << (bestStartIdx + 1) << "-" << (bestStartIdx + w)
        << ", total " << bestSum << endl;
    cout << "Average in best window: " << avg << endl;
    cout << "Highest price: " << *maxPtr << " on day " << bestDay << endl;
    cout << "Output file: windows.txt" << endl;

    return 0;
}

int windowSum(const int* start, int len) {
    int sum = 0;
    const int* end = start + len;
    for (const int* p = start; p < end; p++) {
        sum += *p;
    }
    return sum;
}

const int* highest(const int* first, const int* last) {
    const int* best = first;
    for (const int* p = first + 1; p <= last; p++) {
        if (*p > *best) {
            best = p;
        }
    }
    return best;
}
