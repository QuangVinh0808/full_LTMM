#include "DES.h"
#include "IP.h"
#include "FP.h"
#include "feistel.h"
#include "keySchedule.h"
#include "printState.h"
#include <iostream>

using namespace std;

static void processDES(const unsigned char input[8], const unsigned char key[8], unsigned char output[8], bool decrypt) {
    unsigned char roundKeys[16][48];
    generateRoundKeys(key, roundKeys);

    unsigned char state[64];
    initPermutation(input, state);

    cout << "Sau IP: ";
    printState(state, 64);

    unsigned char L[32];
    unsigned char R[32];

    for (int i = 0; i < 32; i++) {
        L[i] = state[i];
        R[i] = state[i + 32];
    }

    for (int round = 0; round < 16; round++) {
        int keyIndex = round;

        if (decrypt) {
            keyIndex = 15 - round;
        }

        unsigned char fResult[32];
        unsigned char newR[32];

        feistel(R, roundKeys[keyIndex], fResult);

        for (int i = 0; i < 32; i++) {
            newR[i] = L[i] ^ fResult[i];
        }

        for (int i = 0; i < 32; i++) {
            L[i] = R[i];
            R[i] = newR[i];

            // L || R.
            state[i] = L[i];
            state[i + 32] = R[i];
        }

        cout << "Sau vong " << round + 1 << " (K" << keyIndex + 1 << "): ";
        printState(state, 64);
    }

    // R16 || L16.
    for (int i = 0; i < 32; i++) {
        state[i] = R[i];
        state[i + 32] = L[i];
    }

    cout << "Sau doi cho R16 || L16: ";
    printState(state, 64);
    finalPermutation(state, output);
}

void encryptDES(const unsigned char input[8],
                const unsigned char key[8],
                unsigned char output[8]) {
    processDES(input, key, output, false);
}

void decryptDES(const unsigned char input[8],
                const unsigned char key[8],
                unsigned char output[8]) {
    processDES(input, key, output, true);
}