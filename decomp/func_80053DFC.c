typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int func_8005BBFC();
int func_800627E0();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x558))

void func_80053DFC(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x4) = (void *)0x1F800020;
    W(0x520) = (void *)0x1F800030;
    W(0x524) = (void *)0x1F800050;
    W(0x528) = (void *)0x1F800070;
    W(0x52C) = (void *)0x1F800090;
    W(0x530) = (void *)0x1F8000A0;
    func_8005BBFC(arg0, ID, arg1[2], arg3);
    func_800627E0(arg0 + 0x520, ID, arg1[3], arg3);
}
