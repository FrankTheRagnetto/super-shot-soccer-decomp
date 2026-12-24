/* special13_aura_knockdown - Special kind 13: for up to a second and a half, while the player keeps the ball, any opponent (not the goalkeeper) who comes close in front of him is knocked over. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8 pad0C[0x100 - 0x0C];
} Obj;

extern u32 D_800E9780[24];
extern u8 D_800F0F42;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];

void func_80048E44(unsigned short *, unsigned char);
void func_8002E9C0();
int func_8004CB38();
void func_80035F08();
void func_80045C30();
void func_800149AC();
void func_80045ADC();
void func_80014AE0();

void func_80048EA8(Obj *arg0, u8 arg1)
{
    s32 start;
    s32 t;
    s32 i;
    s32 k;
    u8 id;

    func_8002E9C0(func_80048E44, arg0, arg1);
    start = 1;
    if (arg1 < 11) {
        start = 12;
    }
    for (t = 0; t < 90 && D_800F0F42 == arg1; t++) {
        for (i = start; i < start + 10; i++) {
            if (D_800E9780[i] <= 0x12320) {
                Obj *o = &D_800F7D28[i];
                if (o->unk02 != 0x17 &&
                    (s16)func_8004CB38(arg0->unk0A, D_800F9560[i]) >= 0x556) {
                    if ((s16)func_8004CB38(o->spin, D_800F9560[i]) < 0x400) {
                        k = 6;
                    } else {
                        k = 7;
                    }
                    id = i;
                    func_80035F08(arg1, id, D_800F9560[i], k, 0, 1);
                    func_80045C30(id);
                }
            }
        }
        func_800149AC(1);
    }
    func_80045ADC(arg1);
    func_80014AE0();
}
