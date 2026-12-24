/* wait_players_settle - Before a throw-in or a goalkeeper's release, waits (up to one second) until no other outfield player near the ball is still running. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 pad02[0x30 - 2]; s32 speed; u8 pad34[0x100 - 0x34];
} Obj;
extern Obj D_800F7D28[24];
extern u32 D_800E9780[24];
extern s8 D_800ECDC8;
void func_800149AC(s32);

void func_8004DB44(s32 arg0, u8 arg1)
{
    u16 t;
    u16 i;

    while (D_800ECDC8 != 1) {
        func_800149AC(1);
    }
    for (t = 0; t < 60; t++) {
        for (i = 0; i < 22; i++) {
            if (!(D_800F7D28[i].flags & 0x8000)) continue;
            if ((u16)arg1 == i) continue;
            if (i == 0) continue;
            if (i == 11) continue;
            if (D_800E9780[i] > 0x48C83) continue;
            if (D_800F7D28[i].speed > 0) break;
        }
        if (i == 22) return;
        func_800149AC(1);
    }
}
