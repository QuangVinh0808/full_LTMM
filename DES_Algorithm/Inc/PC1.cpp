#include "PC1.h"

const int PC1[56] = {
    57, 49, 41, 33, 25, 17, 9,
    1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27,
    19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29,
    21, 13, 5, 28, 20, 12, 4
};

static void byteToBit(const unsigned char input[8],
                      unsigned char output[64]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            output[i * 8 + j] =
                (input[i] >> (7 - j)) & 0x01;
        }
    }
}

void permutedChoice1(const unsigned char key[8],
                     unsigned char output[56]) {
    unsigned char bits[64];

    byteToBit(key, bits);

    for (int i = 0; i < 56; i++) {
        output[i] = bits[PC1[i] - 1];
    }
}