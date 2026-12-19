#include "printState.h"
#include <iostream>

using namespace std;

void printState(const unsigned char state[], int length) {
    for (int i = 0; i < length; i++) {
        cout << (int)state[i];

        // Nhom moi 4 bit cho de doc
        if ((i + 1) % 4 == 0) {
            cout << " ";
        }
    }

    cout << endl;
}