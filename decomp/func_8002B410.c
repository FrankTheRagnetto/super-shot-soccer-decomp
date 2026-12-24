/* rain_streak_spawn - Starts one rain streak at a random place across the screen at the top, with its falling speed and slant, so the rain keeps coming. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s16 x, y;
    s32 f4;
    s32 f8;
    s32 angle;
    s32 f10;
    s32 f14;
} Star;

extern Star D_800FB668[];
extern s32 D_800FBE08;
extern s32 D_800FBE10;
extern s32 D_800FBDFC;
extern s32 D_800FBE04;
extern s32 D_800FBDF4;
extern s32 D_800FBE0C;
extern s32 D_800FBDF0;
extern s32 D_800FBDEC;
extern s32 fixed_mul(s32, s32);
extern u32 rand_byte(void);

void rain_streak_spawn(u16 i, s32 arg1)
{
    s32 t;

    D_800FB668[i].f4 = D_800FBE08;
    D_800FB668[i].f8 = arg1;
    D_800FB668[i].angle = i << 13;
    t = fixed_mul(i << 13, D_800FBE10) + D_800FBDFC;
    D_800FB668[i].f10 = fixed_mul(D_800FBE04, t);
    D_800FB668[i].f14 = fixed_mul(D_800FBDF4, t);
    t = fixed_mul(D_800FB668[i].angle, D_800FBE0C) + D_800FBDF0;
    D_800FB668[i].x = fixed_mul(D_800FBE04, t) >> 12;
    D_800FB668[i].y = fixed_mul(D_800FBDF4, t) >> 12;
    D_800FBE08 += D_800FBDEC;
    if (D_800FBE08 > 0xC0000) {
        D_800FBE08 -= 0x180000;
        D_800FBDEC = (rand_byte() & 0x7F) + 0x50000;
    }
}
