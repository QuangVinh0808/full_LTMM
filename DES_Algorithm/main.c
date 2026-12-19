#include <iostream>
#include "Inc/IP.h"
#include "Inc/PC1.h"
#include "Inc/printState.h"
#include "Inc/keySchedule.h"

using namespace std;

int main() {
    unsigned char input[8] = {
        0x01, 0x23, 0x45, 0x67,
        0x89, 0xab, 0x4d, 0xef
    };

    unsigned char key[8] = {
        0x01, 0x23, 0x45, 0x67,
        0x89, 0xab, 0x4d, 0xef
    };

    // Test 1: Hoan vi dau IP
    unsigned char state[64];

    initPermutation(input, state);

    cout << "Sau IP:" << endl;
    printState(state, 64);

    unsigned char expectedIP[8] = {
        0xcc, 0x00, 0xcc, 0xff,
        0xb0, 0xaa, 0xf0, 0xaa
    };

    for (int i = 0; i < 64; i++) {
        int expectedBit =
            (expectedIP[i / 8] >> (7 - i % 8)) & 1;

        if (state[i] != expectedBit) {
            cout << "FAIL: IP sai tai bit " << i << endl;
            return 1;
        }
    }

    cout << "PASS: IP." << endl << endl;

    // Test 2: Hoan vi khoa PC-1
    unsigned char key56[56];

    permutedChoice1(key, key56);

    cout << "Sau PC-1:" << endl;
    printState(key56, 56);

    unsigned char expectedPC1[7] = {
        0xb0, 0xcc, 0xaa, 0x0a,
        0xac, 0xcf, 0x00
    };

    for (int i = 0; i < 56; i++) {
        int expectedBit =
            (expectedPC1[i / 8] >> (7 - i % 8)) & 1;

        if (key56[i] != expectedBit) {
            cout << "FAIL: PC-1 sai tai bit " << i << endl;
            return 1;
        }
    }

    cout << "PASS: PC-1." << endl;
        // Sinh va in 16 khoa vong.
    unsigned char roundKeys[16][48];

    generateRoundKeys(key, roundKeys);

    cout << endl << "Cac khoa vong:" << endl;

    for (int round = 0; round < 16; round++) {
        cout << "K" << round + 1 << ": ";
        printState(roundKeys[round], 48);
    }

    // Ket qua cho khoa 0123456789AB4DEF.
    unsigned char expectedKey1[6] = {
        0x03, 0x02, 0x67, 0x9b, 0x49, 0xa5
    };

    unsigned char expectedKey16[6] = {
        0xca, 0x3d, 0x02, 0xb8, 0x70, 0x32
    };

    // Kiem tra khoa vong dau va vong cuoi.
    for (int i = 0; i < 48; i++) {
        int expectedBit1 =
            (expectedKey1[i / 8] >> (7 - i % 8)) & 1;

        int expectedBit16 =
            (expectedKey16[i / 8] >> (7 - i % 8)) & 1;

        if (roundKeys[0][i] != expectedBit1) {
            cout << "FAIL: K1 sai tai bit " << i << endl;
            return 1;
        }

        if (roundKeys[15][i] != expectedBit16) {
            cout << "FAIL: K16 sai tai bit " << i << endl;
            return 1;
        }
    }
    cout << "PASS: K1 va K16." << endl;
    return 0;
}