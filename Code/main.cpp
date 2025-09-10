#include <iostream>
#include "solveQuartic.h"
using namespace std;

int main() {
    double a, b, c;
    cin >> a >> b >> c;
    double x[4];
    int n = solveQuartic(a, b, c, x);

    if (n == -1) {
        cout << "Infinite solutions." << endl;
    } else if (n == 0) {
        cout << "No solution." << endl;
    } else {
        cout << "The equation has " << n << " real solution(s): ";
        for (int i = 0; i < n; i++) cout << x[i] << " ";
        cout << endl;
    }
    return 0;
}
