/* script_play_wait - Starts a 2D screen animation on top of what is already showing and waits until it has finished, used by the skippable title intro. */
typedef unsigned char u8; typedef int s32;

typedef struct { u8 data[0x14]; } Slot;

extern s32 D_800E9628;
extern Slot D_800ECDD0[];
extern Slot D_800ECE48[];

void func_80094164(s32, void *);
s32 func_80094340(Slot *, s32);
void func_800149AC(s32);

void func_80094080(void *arg0, s32 arg1) {
    func_80094164(0, arg0);
    while (arg1 == 0 ? func_80094340(&D_800ECDD0[D_800E9628], 3)
                     : func_80094340(&D_800ECE48[D_800E9628], 3)) {
        func_800149AC(1);
    }
}
