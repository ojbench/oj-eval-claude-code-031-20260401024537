#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.append(3);

    pylist ls3;
    ls3.append(99);

    cout << "ls[1] = " << ls[1] << endl;  // 2

    auto& ref = ls[1];
    cout << "ref (should be 2) = " << ref << endl;  // 2

    ref = ls3;
    cout << "After ref = ls3:" << endl;
    cout << "ls = " << ls << endl;   // Should be [1, [99], 3]
    cout << "ls[1] = " << ls[1] << endl;  // Should be [99]
}
