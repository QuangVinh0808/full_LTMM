#include "keySchedule.h"
#include "PC1.h"

const int SHIFTS[16] = {
    1, 1, 2, 2, 2, 2, 2, 2,
    1, 2, 2, 2, 2, 2, 2, 1
};

const int PC2[48] = {
    14, 17, 11, 24, 1, 5,
    3, 28, 15, 6, 21, 10,
    23, 19, 12, 4, 26, 8,
    16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

static void leftShift(unsigned char half[28], int count) {
    for (int step = 0; step < count; step++) {
        unsigned char first = half[0];

        for (int i = 0; i < 27; i++) {
            half[i] = half[i + 1];
        }

        half[27] = first; // đảo bit đầu xuống cuối
    }
}

static void permutedChoice2(const unsigned char input[56],
                            unsigned char output[48]) {
    for (int i = 0; i < 48; i++) {
        output[i] = input[PC2[i] - 1];
    }
}
void generateRoundKeys(const unsigned char key[8],
                       unsigned char roundKeys[16][48]) {
    unsigned char key56[56];

    permutedChoice1(key, key56);

    unsigned char C[28]; // Nửa trái
    unsigned char D[28]; // Nửa phải

    for (int i = 0; i < 28; i++) {
        C[i] = key56[i];
        D[i] = key56[i + 28];
    }

    for (int round = 0; round < 16; round++) {
        leftShift(C, SHIFTS[round]);
        leftShift(D, SHIFTS[round]);
        unsigned char combined[56];

        for (int i = 0; i < 28; i++) {
            combined[i] = C[i];
            combined[i + 28] = D[i];
        } 
        permutedChoice2(combined, roundKeys[round]);
    }
}