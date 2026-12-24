/* opponent_kicker_to_block_find - Finds the opposing team's controlled player when he is near and in the middle of a kick, so this player can throw himself in the way to block it. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef struct { u8 f0; u8 f1; u8 f2; u8 pad[0x7D]; s16 f80; u8 pad2[0x7E]; } P;
extern u32 D_800E9780[];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern P D_800F7D28[];
extern s16 D_800F9560[];
int angle_diff(int, int);
int opponent_kicker_to_block_find(int arg0, u8 arg1, u8 *arg2) {
    int ret;
    u8 pl;
    P *p;
    P *base;
    ret = -1;
    if (D_800E9780[arg1] < 0x48C84) {
        if (arg1 < 11) {
            pl = D_800E974D;
        } else {
            pl = D_800E974C;
        }
        base = D_800F7D28;
        p = &base[pl];
        if (p->f2 == 0x16) {
            if (D_800E9780[arg1] <= 0x89543) {
                if ((s16)angle_diff(p->f80, D_800F9560[arg1]) > 0x200) {
                    ret = 0;
                    *arg2 = pl;
                }
            }
        }
    }
    return ret;
}
