/* competition_state_unpack - Puts back the progress of a competition (group tables, knockout list and round) from a block of memory, apparently one loaded from the memory card, and completes the League's match calendar. (name and description are a best reading, not yet confirmed) */
typedef int s32;
typedef unsigned char u8;
typedef struct { char d[0x640]; } A;
typedef struct { char d[0x80]; } B;
extern A D_800F9AF0;
extern B D_800FA130;
extern u8 D_800D08AC[8][8];
extern s32 D_800D0834;
extern s32 D_800D0838;
extern s32 D_800D08EC;
extern s32 D_800D08F0;

s32 competition_state_unpack(char *start) {
    char *p = start;
    s32 i;
    s32 j;
    s32 n;
    s32 t;

    D_800F9AF0 = *(A *)p;
    p += sizeof(A);
    D_800FA130 = *(B *)p;
    p += sizeof(B);
    D_800D08EC = ((s32 *)p)[0];
    D_800D08F0 = ((s32 *)p)[1];
    D_800D0834 = ((s32 *)p)[2];
    D_800D0838 = ((s32 *)p)[3];
    i = 0;
    t = p - start;
    n = t + 19;
    for (; i < 8; i++) {
        for (j = i; j < 8; j++) {
            D_800D08AC[j][i] = D_800D08AC[i][j];
        }
    }
    t = n & ~3;
    return t;
}
