/* special_fx_32_setup - Prepares the three on-screen pieces of the effect of special-move kind 32 (the team-spirit move of Paraguay, Germany and Tunisia, probably "Gods Voice" / "German Spirit" / "African Soul") for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
int func_8005F33C();
int func_800646A4();
int func_80064A14();

#define W(o) (*(void **)((u8 *)arg0 + (o)))
#define ID (*(u16 *)((u8 *)arg0 + 0x6C))

void func_80058B5C(u8 *arg0, u8 *arg1, s32 arg2, u8 arg3) {
    ID = arg2;
    W(0x0) = (void *)0x1F800000;
    W(0x8) = (void *)0x1F800024;
    func_800646A4(arg0, ID, arg1[2], arg3);
    func_80064A14(arg0 + 0x8, ID, arg1[3], arg3);
    func_8005F33C(arg0 + 0x10, ID, arg1[4], arg3);
}
