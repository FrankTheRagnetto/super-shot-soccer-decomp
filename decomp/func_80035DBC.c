/* player_knocked_down_by_tackle - Knocks a player to the ground after an opponent tackles or charges him; if he had the ball he loses it and the tackler is counted as last to touch it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; u8 pad04[0x82 - 4]; s16 unk82; u8 pad84[0xBD - 0x84];
    u8 unkBD; u8 padBE; u8 unkBF; u8 padC0[2]; u8 unkC2; u8 padC3[0x100 - 0xC3];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800F958E;
extern u8 D_800F958F;
void D_80036074();
void func_80045C30(u8);
void func_8004EF9C(Obj *, u8, s32, s32);
void func_8002E9C0(void (*)(), Obj *, u8);
void func_800721EC(u8);

void func_80035DBC(u8 arg0, u8 arg1, s16 arg2, u8 arg3, s8 arg4)
{
    Obj *o;
    Obj *base = D_800F7D28;
    o = &base[arg1];

    o->unkBD = 10;
    o->unkBF = arg0;
    o->unk02 = 0x17;
    o->unkC2 = arg3;
    o->unk82 = arg2;
    o->flags |= 0x2000;
    if (arg3 != 2) {
        func_80045C30(arg1);
    }
    if (D_800F0F42 == arg1) {
        D_800F0F42 = 0x17;
        D_800F0EE5 = 0x17;
        D_800F7C71 = arg0;
        func_8004EF9C(&base[arg0], arg0, 7, 3);
    } else if (D_800F0EE5 == arg1) {
        D_800F0EE5 = 0x17;
    }
    func_8002E9C0(D_80036074, &D_800F7D28[arg1], arg1);
    func_800721EC(arg1);
    if (arg4 == 1) {
        if (arg0 < 11) {
            D_800F958E = 3;
        } else {
            D_800F958F = 3;
        }
    }
}
