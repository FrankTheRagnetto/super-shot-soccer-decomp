/* competition_state_pack - Copies the progress of the current competition (group tables, knockout list and round) into a block of memory, apparently to be saved on the memory card, and tells how big it is. (name and description are a best reading, not yet confirmed) */
typedef int s32;
typedef struct { char d[0x640]; } A;
typedef struct { char d[0x80]; } B;
extern A D_800F9AF0;
extern B D_800FA130;
extern s32 D_800D0834;
extern s32 D_800D0838;
extern s32 D_800D08EC;
extern s32 D_800D08F0;

s32 competition_state_pack(char *arg0) {
    char *p = arg0;
    *(A *)p = D_800F9AF0;
    p += sizeof(A);
    *(B *)p = D_800FA130;
    p += sizeof(B);
    ((s32 *)p)[0] = D_800D08EC;
    ((s32 *)p)[1] = D_800D08F0;
    ((s32 *)p)[2] = D_800D0834;
    ((s32 *)p)[3] = D_800D0838;
    p += 4;
    p += 4;
    p += 4;
    p += 4;
    return (p - arg0 + 3) & ~3;
}
