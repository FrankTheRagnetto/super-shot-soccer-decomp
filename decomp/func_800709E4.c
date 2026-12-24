/* fx_debris_spawn_b - Throws one bit of the follow-up special-shot effect from a spot with random sideways push, random upward speed and random spin. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct Ent {
    u8 pad00[0xE];
    u16 unk0E;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 pad14[2];
} Ent;

typedef struct Obj {
    u8 pad00[0x40];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[2];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s16 unk60;
    s16 unk62;
    u8 unk64;
    u8 unk65;
} Obj;

extern Ent D_800D53D0[];

int func_80075118();
u32 func_80074FF8();
u32 func_80075088();

void func_800709E4(Obj *o, s16 *pos, u8 idx)
{
    Ent *e = &D_800D53D0[idx];

    o->unk65 = 1;
    o->unk60 = 0;
    o->unk62 = 0;
    o->unk54 = (func_80075118((u8)(e->unk10 * 2)) - e->unk10) << 12;
    o->unk5C = (func_80075118((u8)(e->unk11 * 2)) - e->unk11) << 12;
    o->unk58 = -((func_80074FF8() % e->unk12 + e->unk13) << 12);
    o->unk4C = func_80075088() % e->unk0E;
    o->unk4E = func_80075088() % e->unk0E;
    o->unk50 = func_80075088() % e->unk0E;
    o->unk40 = pos[0];
    o->unk44 = pos[1];
    o->unk48 = pos[2];
    o->unk64 = func_80074FF8() % 3;
}
