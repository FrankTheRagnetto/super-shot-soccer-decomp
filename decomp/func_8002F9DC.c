/* opponent_sliding_near_ball - Tells whether any opponent is in the middle of a sliding tackle while this player is close to the ball; no use of it was found in the game. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; u8 pad[0x6C]; u16 anim; u8 pad2[0x90]; } P;
extern P D_800F7D28[];
extern u32 D_800E9780[];

s32 opponent_sliding_near_ball(u8 arg0) {
    u16 i;
    u16 end;
    i = 1;
    if (arg0 < 11) {
        i = 12;
    }
    end = i + 10;
    for (; i < end; i++) {
        P *p = &D_800F7D28[i];
        if (p->flags & 0x8000) {
            if (D_800E9780[arg0] <= 0x48C83) {
                u16 a = p->anim & 0xFFFE;
                if (a == 0xDE) {
                    return 1;
                }
                if (a == 0xE0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
