/* match_unfreeze - Ends a pause or replay: shows the newest recorded frame, puts every player and the ball back exactly as they were and lets the match run again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { s16 v; } Word;

extern u8 D_800ECDF8;
extern u8 D_800F7852;
extern u16 D_800FBE52;
extern u8 D_800FBE75;
extern u8 D_800FC1C4;

void func_8002D0D0(Word);
void func_8002D810(void);
void func_8008BCCC(void);
void func_80014728(s32);
void func_8002E8E4(void);

void func_8002CC28(void) {
    Word w;
    w.v = D_800FBE52 << 8;
    func_8002D0D0(w);
    func_8002D810();
    D_800F7852 = 0;
    func_8008BCCC();
    func_80014728(2);
    func_80014728(3);
    func_80014728(0xC);
    func_80014728(0xD);
    func_80014728(5);
    func_80014728(0xE);
    func_80014728(0xF);
    func_8002E8E4();
    func_80014728(9);
    D_800FBE75 = 0;
    D_800ECDF8 = D_800FC1C4;
}

