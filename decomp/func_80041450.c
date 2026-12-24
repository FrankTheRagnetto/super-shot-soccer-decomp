/* ai_special_shot_try - Lets a computer player roll the dice on using one of his (up to 3) special shots, with a chance that depends on where the ball is on the pitch and how close the opponents are. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern u8 D_800D3508[][21];
extern u16 D_800F0E94;

u32 special_shot_available(u8, s32, s32);
s32 opponent_near_ball(void *, u8, s32);
u32 percent_scale_u8(u32, s32);
u32 rand_byte(void);

u32 ai_special_shot_try(void *obj, u8 p)
{
    s32 i;
    u32 r;
    u8 k;
    u32 v;

    for (i = 0; i < 3; i++) {
        r = special_shot_available(p, i, 1);
        k = r / 3;
        if (k == 0x20) {
            k = 0x14;
        }
        if (r == 0x6A || k > 0x14) {
            continue;
        }
        v = D_800D3508[D_800F0E94][k];
        switch (k) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            if (opponent_near_ball(obj, p, 0x28D71) == 0) {
                v = percent_scale_u8(v, 10);
            }
            if (opponent_near_ball(obj, p, 0x123210) == -1) {
                v = percent_scale_u8(v, 0x96);
            }
            break;
        case 10:
            if (opponent_near_ball(obj, p, 0x28D71) == 0) {
                v = percent_scale_u8(v, 0x96);
            } else {
                v = percent_scale_u8(v, 10);
            }
            break;
        case 20:
            break;
        }
        if (v != 0 && rand_byte() < v) {
            return r;
        }
    }
    return 0x6A;
}
