/* special_fx_17_setup - Prepares the pieces of the on-screen effect of special-shot kind 17 (shots 0x33-0x35, owned by team 2 and team 15 record 7) for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
void func_800627E0(s32 *, u16, u8, u8);
void func_8005BBFC(s32 *, u16, u8, u8);
void func_8005B810(s32 *, u16, u8, u8);
void func_80062CF4(s32 *, u16, u8, u8);

void func_80055664(s32 *p, u8 *q, u16 a, u8 b)
{
    *(u16 *)(p + 0x1BD) = a;
    p[0] = 0x1F800000;
    p[1] = 0x1F800020;
    p[2] = 0x1F800040;
    p[3] = 0x1F800060;
    p[4] = 0x1F800070;
    p[0xE] = 0x1F800078;
    p[0xF] = 0x1F800098;
    p[0x157] = 0x1F8000A8;
    p[0x156] = 0x1F8000C8;
    p[0x18A] = 0x1F8000EC;
    p[0x18B] = 0x1F80010C;
    p[0x18C] = 0x1F80012C;
    p[0x18D] = 0x1F80014C;
    p[0x18E] = 0x1F80015C;
    p[0x18F] = 0x1F800164;
    func_800627E0(p, *(u16 *)(p + 0x1BD), q[2], b);
    func_8005BBFC(p + 0xE, *(u16 *)(p + 0x1BD), q[3], b);
    func_8005B810(p + 0x156, *(u16 *)(p + 0x1BD), q[4], b);
    func_80062CF4(p + 0x18A, *(u16 *)(p + 0x1BD), q[5], b);
}
