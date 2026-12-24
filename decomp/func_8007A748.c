/* special_shot_f01_lob - Fires the special shot of family 1: a high lob towards the goal the kicker attacks, longer the farther away he is. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F9428[];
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

void func_8007A748(s32 arg0)
{
    s32 a;
    u32 r;
    s32 sp;
    u8 *p;
    u8 id;

    id = arg0;
    func_800921EC(8, id);
    func_8007CA80();
    func_8007A478(id, 0, 1);
    a = func_8004B834(D_800F9428, id);
    r = SquareRoot0_v3(func_8004B908(D_800F9428, id)) << 12;
    if (r > 0x155554F) {
        r = 0x155554F;
    }
    if (r < 0xAAAAA7) {
        r = 0xAAAAA7;
    }
    sp = func_80075D64(r + 0x10CC000, 0x41000);
    p = D_800F9428 - 0x1700;
    *(s16 *)(p + 0x1704) = a;
    *(s32 *)(p + 0x1730) = sp;
    *(s32 *)(p + 0x1724) = sp;
    *(s32 *)(p + 0x1728) = 0x8000;
    *(s32 *)(p + 0x178C) = *(s32 *)(p + 0x1718) - func_80075D48(rsin(a), r);
    *(s32 *)(p + 0x1790) = *(s32 *)(p + 0x171C) - func_80075D48(rcos_v3(a), r);
    *(s16 *)(p + 0x176C) = func_80075D64(r, sp) >> 12;
    func_8002DB80();
    func_80014550(&D_80079C8C, 0x27);
}
