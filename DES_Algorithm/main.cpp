#include <iostream>
#include <iomanip>
#include "DES.h"

using namespace std;

void printHex(const unsigned char data[8]) {
    for (int i = 0; i < 8; i++) {
        cout << hex << setw(2) << setfill('0')
             << (int)data[i];
    }

    cout << dec << setfill(' ') << endl;
}

int main() {
    unsigned char key[8] = {
        0x01, 0x23, 0x45, 0x67,
        0x89, 0xab, 0x4d, 0xef
    };

    unsigned char plaintext[8] = {
        0x01, 0x23, 0x45, 0x67,
        0x89, 0xab, 0x4d, 0xef
    };

    unsigned char expectedCiphertext[8] = {
        0xf3, 0xb7, 0xd2, 0xb3,
        0xb9, 0x04, 0xcc, 0xe3
    };

    unsigned char ciphertext[8];
    unsigned char decrypted[8];

    cout << "=== MA HOA DES ===" << endl;

    encryptDES(plaintext, key, ciphertext);

    cout << "Ban ma HEX: ";
    printHex(ciphertext);

    for (int i = 0; i < 8; i++) {
        if (ciphertext[i] != expectedCiphertext[i]) {
            cout << "FAIL: Ma hoa sai tai byte "
                 << i << endl;
            return 1;
        }
    }

    cout << "PASS: Ma hoa." << endl;

    cout << endl << "=== GIAI MA DES ===" << endl;
    decryptDES(expectedCiphertext, key, decrypted);

    cout << "Ban ro khoi phuc HEX: ";
    printHex(decrypted);

    for (int i = 0; i < 8; i++) {
        if (decrypted[i] != plaintext[i]) {
            cout << "FAIL: Giai ma sai tai byte "
                 << i << endl;
            return 1;
        }
    }

    cout << "PASS: Giai ma." << endl;

    return 0;
}