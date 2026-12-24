/* auto_tackle_in_reach - Tells whether a defender is close enough to the ball carrier to lunge for the ball automatically; he can do it from farther away when he comes from the front than from behind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x18 - 0x08];
    s32 x; s32 y; s32 z;
    u8 pad24[0xBD - 0x24];
    u8 unkBD; u8 unkBE;
    u8 padBF[0x100 - 0xBF];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800E9624, D_800F0EE5, D_800F0F42;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
s32 func_8004CB38(s32, s32);

s32 func_80040A2C(Obj *obj, u8 idx)
{
    s32 ret = -1;
    u32 d;
    s32 a;

    if (obj->unkBD == 0 && D_800E9624 == 0) {
        if (obj->unkBE == 0) {
            if (D_800F7D28[23].z <= 0x28F5B) {
                d = D_800E9780[idx];
                a = (s16)func_8004CB38(D_800F9560[idx], D_800F7D28[D_800F0EE5].spin);
                if (a >= 0x556) {
                    if (d < 0x67C9) ret = 0;
                } else if (d < D_800E9780[D_800F0F42]) {
                    if (d < 0x2E69) ret = 0;
                } else if (a >= 0x201) {
                    if (d < 0x2341) ret = 0;
                } else {
                    a = (s16)func_8004CB38(D_800F9560[idx], obj->spin);
                    if (a < 0x400) {
                        if (d < 0x1210) ret = 0;
                    }
                }
            }
        } else {
            ret = 0;
        }
    }
    return ret;
}
