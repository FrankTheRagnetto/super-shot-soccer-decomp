/* ai_dribble_sprint_choose - Decides whether a computer player with the ball sprints: only when an opponent is chasing close by and none stands in his path, and then only by a chance from his team's behaviour record. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u16 flags; u8 pad[0xFE]; } Obj;
extern Obj D_800F7D28[24];
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern s32 stub_return_zero(u8);
extern s32 angle_diff(s32, s32);
extern u32 rand_byte(void);

s32 ai_dribble_sprint_choose(s32 a0, u8 a1, s16 a2, u8 a3) {
    u16 i;
    u16 start;
    s32 flag;

    if (stub_return_zero(a1) != -1) {
        start = 1;
        if (a1 < 11) {
            start = 12;
        }
        for (i = start; i < start + 10; i++) {
            if (!(D_800F7D28[i].flags & 0x2000) && D_800E9780[i] < 0xDEA99) {
                if ((s16)angle_diff(a2, D_800F9560[i]) > 0x600) {
                    return 1;
                }
                if (D_800E9780[i] < 0x718E4) {
                    flag = 1;
                }
            }
        }
        if (flag != 1) {
            return 1;
        }
        if (rand_byte() < a3) {
            return 2;
        }
    }
    return 1;
}
