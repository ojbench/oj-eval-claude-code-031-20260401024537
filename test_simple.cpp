#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    // Simplified test
    pylist ls3;
    ls3.append(6);

    pylist ls;
    ls.append(1);
    ls[0] = ls3;

    cout << "ls = " << ls << endl;  // Should be [[6]]
    cout << "ls[0] = " << ls[0] << endl;  // Should be [6]
    cout << "ls[0][0] = " << ls[0][0] << endl;  // Should be 6

    ls[0].append(7);
    cout << "After ls[0].append(7):" << endl;
    cout << "ls = " << ls << endl;  // Should be [[6, 7]]
    cout << "ls3 = " << ls3 << endl;  // Should be [6, 7]
    cout << "ls[0][1] = " << ls[0][1] << endl;  // Should be 7
}
