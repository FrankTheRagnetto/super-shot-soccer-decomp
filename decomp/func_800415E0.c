/* ai_offball_special_try - Decides whether a computer player without the ball uses one of his team's three off-ball special moves (slots 4-6, kinds 21-32), with chances by pitch zone and boosted or cut by how close he is to the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800D3850[][12];
extern u16 D_800F0E94;
extern u32 D_800E9780[];

u32 special_shot_available(u8, s32, s32);
u32 percent_scale_u8(u32, s32);
u32 rand_byte(void);

u32 ai_offball_special_try(void *obj, u8 p, s32 mode)
{
    s32 i;
    u32 r;
    u8 k;
    u32 v;

    for (i = 0; i < 3; i++) {
        r = special_shot_available(p, i + 3, 1);
        k = r / 3;
        if (r == 0x6A || k < 0x15 || k > 0x20) {
            continue;
        }
        v = D_800D3850[D_800F0E94][k - 0x15];
        switch (k) {
        case 3:
            break;
        case 0x15:
        case 0x16:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
            if (mode == 0) {
                if (D_800E9780[p] > 0x718E3) {
                    v = percent_scale_u8(v, 10);
                } else {
                    v = percent_scale_u8(v, 0x96);
                }
            }
            break;
        case 0x17:
            if (mode == 0) {
                if (D_800E9780[p] > 0x12320F) {
                    v = percent_scale_u8(v, 10);
                } else {
                    v = percent_scale_u8(v, 0x96);
                }
            }
            break;
        case 0x1C:
            if (mode == 0) {
                if (D_800E9780[p] <= 0x12320) {
                    v = percent_scale_u8(v, 10);
                }
                if (D_800E9780[p] > 0x170290) {
                    v = percent_scale_u8(v, 0x96);
                }
            }
            break;
        case 0x1D:
        case 0x1E:
        case 0x1F:
            if (mode == 1) {
                v = 0;
            }
            break;
        case 0x20:
            break;
        }
        if (v != 0 && rand_byte() < v) {
            return r;
        }
    }
    return 0x6A;
}
