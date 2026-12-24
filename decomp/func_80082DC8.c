/* keeper_attackers_far - Tells the goalkeeper whether every opposing outfield player on the pitch is at least a given distance from him and from the ball, so he can choose a calmer save. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; char pad[0xFE]; } P;
extern P D_800F7D28[]; extern u32 D_800E9780[];
extern u32 D_800EC598[][22];
s32 keeper_attackers_far(u8 arg0, u32 arg1) {
    u16 i;
    u16 start;
    if (arg0 < 11) {
        start = 12;
    } else {
        start = 1;
    }
    for (i = start; i < start + 10; i++) {
        if ((D_800F7D28[i].flags & 0xA000) == 0x8000) {
            if (D_800EC598[arg0][i] < arg1 || D_800E9780[i] < arg1) {
                return 0;
            }
        }
    }
    return -1;
}
