#ifndef FEISTEL_H
#define FEISTEL_H

void feistel(const unsigned char R[32],
             const unsigned char roundKey[48],
             unsigned char output[32]);

#endif