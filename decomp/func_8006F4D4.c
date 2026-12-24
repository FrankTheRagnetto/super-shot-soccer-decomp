/* fx_debris_spawn_a - Throws one bit (like a clod or spark) of special-shot effect kind 0 from a spot with a random sideways push, random upward speed and random spin. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u16 mod;
    u8 a;
    u8 b;
    u8 c;
    u8 pad[1];
} Ent;

typedef struct {
    u8 pad0[0x40];
    s32 x;
    s32 y;
    s32 z;
    s16 r0;
    s16 r1;
    s16 r2;
    s16 pad52;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s16 unk60;
    s16 unk62;
    u8 unk64;
    u8 unk65;
} Work;

extern Ent D_800D5368[];
u32 rand_below();
u32 rand_byte();
u32 rand16();

void fx_debris_spawn_a(Work *w, s16 *pos, u8 idx)
{
    Ent *e;

    e = &D_800D5368[idx];
    w->unk65 = 1;
    w->unk60 = 0;
    w->unk62 = 0;
    w->unk54 = (rand_below((u8)(e->a * 2)) - e->a) << 12;
    w->unk5C = (rand_below((u8)(e->a * 2)) - e->a) << 12;
    w->unk58 = -((rand_byte() % e->b + e->c) << 12);
    w->r0 = rand16() % e->mod;
    w->r1 = rand16() % e->mod;
    w->r2 = rand16() % e->mod;
    w->x = pos[0];
    w->y = pos[1];
    w->z = pos[2];
    w->unk64 = rand_byte() % 3;
}
