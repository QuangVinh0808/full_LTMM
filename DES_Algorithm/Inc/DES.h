#ifndef DES_H
#define DES_H

void encryptDES(const unsigned char input[8],
                const unsigned char key[8],
                unsigned char output[8]);

void decryptDES(const unsigned char input[8],
                const unsigned char key[8],
                unsigned char output[8]);

#endif