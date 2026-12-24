/* fx28_falling_bit_spawn - Starts one of the small sinking pictures of special-move kind 28 at a random place near the given spot, with a random rocking speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Entry;

typedef struct {
    s16 pos[3];
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    u8 unk16;
    u8 unk17;
    u8 unk18;
} Obj;

extern Entry D_800D52B8[];
u16 func_80075088(void);

void func_8006D79C(Obj *arg0, s16 *arg1, u8 arg2) {
    Entry *e;
    s32 half;
    s32 i;
    s16 t;

    e = &D_800D52B8[arg2];
    arg0->unk16 = 0x80;
    arg0->unk18 = 3;
    arg0->unk17 = 1;
    arg0->unk14 = 0;
    arg0->unk6 = 0x400;
    func_80075088();
    arg0->unk8 = 0;
    arg0->unkC = (func_80075088() % (half = e->unk4 >> 1) + half) * 15;
    arg0->unk10 = 0;
    for (i = 0; i < 3; i++) {
        t = func_80075088() % 200; t -= 100; arg0->pos[i] = t + arg1[i];
    }
}
