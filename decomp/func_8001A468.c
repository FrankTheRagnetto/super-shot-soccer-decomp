/* squad_find_starter - Tells at which of the first 11 squad places a given player sits (11 if he is not a starter); used to find the team's special-shot star. */
#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { u8 b[8]; } E;
extern E D_800FA338[][20];
int squad_find_starter(int bank, int id) {
    int i;
    for (i = 0; i < 11; i++) {
        if (id == D_800FA338[bank][i].b[0]) {
            break;
        }
    }
    return i;
}
