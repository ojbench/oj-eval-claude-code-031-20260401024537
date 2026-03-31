#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.append(3);

    pylist ls2 = ls;
    cout << "ls = " << ls << endl;   // [1, 2, 3]
    cout << "ls2 = " << ls2 << endl;  // [1, 2, 3]

    pylist ls3;
    ls3.append(99);

    cout << "Before assignment ls[1] = " << ls[1] << endl;  // 2
    ls[1] = ls3;
    cout << "After ls[1] = ls3:" << endl;
    cout << "ls = " << ls << endl;   // [1, [99], 3]
    cout << "ls2 = " << ls2 << endl;  // [1, [99], 3]

    cout << "Now ls2[2] = ls[1]:" << endl;
    ls2[2] = ls[1];
    cout << "ls = " << ls << endl;   // [1, [99], [99]]
    cout << "ls2 = " << ls2 << endl;  // [1, [99], [99]]
}
