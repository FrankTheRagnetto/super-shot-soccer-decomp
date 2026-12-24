/* rand_below - Gives a random number from 0 up to (not including) n. */
typedef unsigned char u8; typedef int s32;
int rand_byte();
u8 rand_below(u8 arg0) {
    return (rand_byte() * arg0) >> 8;
}
