/* special_shot_finish - Ends a team's special shot: if its effect was still on, starts the follow-up effect when that shot has one, then clears the marks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, b, c; } Tri;
extern Tri D_800FC374[2];
extern u8 D_800D16C4[];
void D_800515CC(void);
int func_800147C0(int);
void func_8004B47C(int, int);
void func_800762CC(void);
void func_80014644(void *, int, int, int, int);
void func_800147A8(int);
void func_800469C8(void);

void func_80045ADC(u8 p)
{
    s32 slot;
    s32 slot2;
    s32 side;
    s32 r;
    s32 c;

    if (p < 11) {
        slot = 10;
        slot2 = 14;
        side = 0;
    } else {
        slot = 11;
        slot2 = 15;
        side = 1;
    }
    if (D_800FC374[side].a != 0x20) {
        r = func_800147C0(slot);
        if (r == 1) {
            func_8004B47C(p, 0x1000);
            func_800762CC();
            c = D_800FC374[side].c;
            if (D_800D16C4[c / 3] != 0xFF) {
                func_80014644(D_800515CC, slot, p, c, r);
            }
        }
        D_800FC374[side].a = 0x6A;
        D_800FC374[side].c = 0x6A;
        func_800147A8(slot2);
    }
    func_800469C8();
}
