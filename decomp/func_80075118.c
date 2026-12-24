/* rand_below - Gives a random number from 0 up to (not including) n. */
typedef unsigned char u8; typedef int s32;
int func_80074FF8();
u8 func_80075118(u8 arg0) {
    return (func_80074FF8() * arg0) >> 8;
}
