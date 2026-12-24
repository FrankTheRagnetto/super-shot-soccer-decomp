/* players_settled_check - Each frame, after a short countdown, says whether every other player near the ball has stopped, so a restart can be taken. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 pad[0x2E];
    s32 val;
    u8 pad2[0xCC];
} Ent;

extern s8 D_800ECDC8;
extern u32 D_800E9780[];
extern Ent D_800F7D28[];

s32 players_settled_check(s32 arg0, u8 arg1, u16 *arg2) {
    u16 i;

    if (D_800ECDC8 == 1) {
        if (*arg2 != 0) {
            *arg2 = *arg2 - 1;
        } else {
            for (i = 0; i < 22; i++) {
                if (D_800F7D28[i].flags & 0x8000) {
                    if (arg1 != i) {
                        if (D_800E9780[i] <= 0x48C83 && D_800F7D28[i].val > 0) {
                            return -1;
                        }
                    }
                }
            }
            return 0;
        }
    }
    return -1;
}
