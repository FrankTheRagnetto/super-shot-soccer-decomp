/* match_records_clear - Wipes the match records before a new match: goals per period, the goal list, the team statistics and each player's shot tally. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 f0, f1, f2, f3, f4, f5; u8 pad[6]; } Unk12;
typedef struct { u8 f0, f1, f2, f3, f4, f5, f6, f7; } Unk8;
extern u8 D_8010C598[];
extern u8 D_8010C774;
extern Unk12 D_8010C5A8[32];
extern Unk8 D_8010C728[2];
extern u8 D_8010C738[2][20];
void match_records_clear(void) {
    s32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 2; i++) {
        for (j = 4; j >= 0; j--) {
            D_8010C598[i * 4 + i + j] = 0;
        }
    }
    D_8010C774 = 0;
    for (i = 0; i < 32; i++) {
        D_8010C5A8[i].f0 = 0;
        D_8010C5A8[i].f1 = 0;
        D_8010C5A8[i].f2 = 0;
        D_8010C5A8[i].f4 = 0;
        D_8010C5A8[i].f5 = 0;
    }
    for (i = 0; i < 2; i++) {
        D_8010C728[i].f0 = 0;
        D_8010C728[i].f1 = 0;
        D_8010C728[i].f2 = 0;
        D_8010C728[i].f3 = 0;
        D_8010C728[i].f4 = 0;
        D_8010C728[i].f5 = 0;
        D_8010C728[i].f6 = 0;
        D_8010C728[i].f7 = 0;
    }
    for (i = 0; i < 2; i = k) {
        k = i + 1;
        for (j = 19; j >= 0; j--) {
            D_8010C738[i][j] = 0;
        }
    }
}
