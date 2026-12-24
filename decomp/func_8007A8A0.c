/* special_shot_curve - Fires the curling shot (special shot kinds 2 and 18, and the volley of a ball in the air): the ball flies to the goal in an arc that bends sideways by the amount given, with gentle lift. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F9428[];
extern s32 D_801029C8[];
extern s32 D_80079C8C;
void func_800921EC(s32, u8);
void func_8007CA80(void);
void func_8007A478(u8, s32, s32);
s32 func_8004B834(u8 *, u8);
s32 func_8004B908(u8 *, u8);
s32 SquareRoot0_v3(s32);
s32 func_80075D64(s32, s32);
s32 func_80075D48(s32, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
void func_8002DB80(void);
void func_80014550(s32 *, s32);

void func_8007A8A0(s32 arg0, s16 arg1)
{
    s32 a;
    u32 r;
    s32 sp;
    s32 d;
    u8 *p;
    u8 id;

    id = arg0;
    func_800921EC(8, id);
    func_8007CA80();
    func_8007A478(id, 0, 2);
    a = func_8004B834(D_800F9428, id);
    r = SquareRoot0_v3(func_8004B908(D_800F9428, id)) << 12;
    if (r > 0x155554F) {
        r = 0x155554F;
    }
    if (r < 0xAAAAA7) {
        r = 0xAAAAA7;
    }
    sp = func_80075D64(r + 0x1766000, 0x44000);
    p = D_800F9428 - 0x1700;
    *(s32 *)(p + 0x1730) = sp;
    *(s32 *)(p + 0x1724) = func_80075D48(sp, 0x700);
    *(s32 *)(p + 0x1728) = 0x4000;
    *(s32 *)(p + 0x178C) = *(s32 *)(p + 0x1718) - func_80075D48(rsin(a), r);
    *(s32 *)(p + 0x1790) = *(s32 *)(p + 0x171C) - func_80075D48(rcos_v3(a), r);
    d = func_80075D64(func_80075D48(r, 0x1199), sp) >> 12;
    *(s16 *)(p + 0x176C) = d;
    *(s16 *)(p + 0x1704) = (a + arg1 / 2) & 0xFFF;
    if (d == 0) {
        d = 1;
    }
    *(s16 *)(p + 0x1706) = -(arg1 / d);
    D_801029C8[0] = 0;
    D_801029C8[1] = d;
    func_8002DB80();
    func_80014550(&D_80079C8C, 0x27);
}
