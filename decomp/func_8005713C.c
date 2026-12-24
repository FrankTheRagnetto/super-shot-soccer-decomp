typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int func_8005FBCC();
int func_80061110();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x2C))

void func_8005713C(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x10) = (void *)0x1F800000;
    W(0x14) = (void *)0x1F800020;
    W(0x18) = (void *)0x1F800040;
    W(0x0) = (void *)0x1F800050;
    W(0x4) = (void *)0x1F800070;
    W(0x8) = (void *)0x1F800090;
    func_80061110(arg0 + 0x10, ID, arg1[2], arg3);
    func_8005FBCC(arg0, ID, arg1[3], arg3);
}
