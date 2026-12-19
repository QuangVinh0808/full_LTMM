#ifndef KEY_SCHEDULE_H
#define KEY_SCHEDULE_H

void generateRoundKeys(const unsigned char key[8],
                       unsigned char roundKeys[16][48]);

#endif