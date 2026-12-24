/* special15_charge_knock_loop - The hitting part of the charge special (kind 15): for about half a second, while the player keeps the ball, everyone close to him from either team is knocked over, except the goalkeepers. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    u8  pad04[0xD1 - 0x04];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[24];
extern u8  D_800F0F42;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

void func_8008EE90();
void func_80035F08(u8, u8, s16, s32, s32, u8);
void func_800149AC(s32);
void func_80045ADC(u8);
void func_80014AE0();

void func_800492F0(u8 p)
{
    s32 k;
    s32 i;
    u8 side;

    func_8008EE90();
    side = p >= 11;
    for (k = 0; k < 0x24 && D_800F0F42 == p; k++) {
        for (i = 0; i < 0x16; i++) {
            if ((D_800F7D28[i].flags & 0x8000) && p != i && i != 0 && i != 11
                && D_800F7D28[i].unk02 != 0x17 && D_800E9780[i] <= 0x1C6E38) {
                s32 t = i >= 11;
                if (side == t) {
                    t = 0;
                } else {
                    t = 1;
                }
                func_80035F08(p, i, D_800F9560[i], 8, 0, t);
            }
        }
        func_800149AC(1);
    }
    func_80045ADC(p);
    D_800F7D28[p].kick = 0x6A;
    func_80014AE0();
}
