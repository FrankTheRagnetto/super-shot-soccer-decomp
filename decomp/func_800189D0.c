/* knockout_team_count - Tells how many teams started the knockout phase (16 in Cup and Knockout), so the bracket screen knows how many rounds to draw. */
typedef int s32;
typedef unsigned char u8;

typedef struct { u8 b[0x11]; } Rec11;

extern s32 D_800D08EC;
extern s32 D_800D08F0;
extern Rec11 D_800FA130[];

s32 func_800189D0(void) {
    return D_800D08EC;
}

Rec11 *func_800189E0(void) {
    return &D_800FA130[D_800D08F0];
}

s32 func_80018A00(void) {
    return D_800D08F0;
}
