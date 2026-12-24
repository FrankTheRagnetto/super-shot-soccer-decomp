/* replay_frame_show - Puts all the players, the ball and the goal net exactly as they were at one recorded moment, blending between two recorded frames so slow motion looks smooth. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    s16 x, y, z;
    u8 flags, b7, b8, b9, bA, bB, bC, bD, bE, bF;
} Ent;
typedef struct {
    u16 flags;
    u8 pad2[6];
    s16 x8, xA, xC, xE, x10, x12;
    u8 pad14[4];
    s32 px, py, pz;
    u8 pad24[0x4A];
    u16 x6E;
    u8 x70, x71, x72, x73;
    u8 x74, x75;
    u16 x76;
    u8 x78, x79;
    u8 pad7A[0x86];
} Obj;
typedef struct { s16 v; } Tick;
extern u8 D_800F0F40;
extern u8 D_800F0F41;
extern u8 D_800F0F42;
extern s8 D_800FBE44[];
extern u8 D_800FBE4C;
extern s32 D_800FC388[];
extern u8 *D_800FBE70;
extern Obj D_800F7D28[];
extern s16 D_800FC1BC[];
extern u8 D_800FC1C0[];
extern u8 D_800FC1C2[];
extern u8 D_80102850[];
void goal_net_replay_set(s32);

void replay_frame_show(Tick arg)
{
    u32 f0, f1;
    s32 frac, inv;
    Ent *p0, *p1;
    Obj *o;
    s32 i;
    s32 v;

    if (D_800FBE44[0] == 0) {
        return;
    }
    f0 = (u8)(arg.v >> 8);
    p0 = (Ent *)&D_800FBE70[f0 * 0x180 + 2];
    f0++;
    if (f0 >= 0x78) {
        f0 = 0;
    }
    p1 = (Ent *)&D_800FBE70[f0 * 0x180 + 2];
    frac = arg.v & 0xFF;
    inv = 0x100 - frac;
    o = D_800F7D28;
    for (i = 0; i < 22; i++) {
        o->px = (p0->x * inv + p1->x * frac) << 4;
        o->py = (p0->y * inv + p1->y * frac) << 4;
        o->pz = (p0->z * inv + p1->z * frac) << 4;
        if (p0->flags & 0x80) {
            o->flags |= 0x8000;
        } else {
            o->flags &= 0x7FFF;
        }
        if (p0->flags & 4) {
            o->flags |= 0x400;
        } else {
            o->flags &= 0xFBFF;
        }
        if (p0->flags & 0x10) {
            o->x70 |= 0x10;
        } else {
            o->x70 &= 0xEF;
        }
        v = (p0->flags << 2) & 0x100;
        v |= p0->b8;
        o->x6E = v;
        {
            s32 w = (p0->flags << 3) & 0x100;
            w |= p0->b9;
            o->x76 = w;
        }
        o->x73 = p0->bA;
        o->x78 = p0->bB;
        o->x79 = p0->bC;
        o->xA = (s8)p0->b7 << 4;
        o->xC = (s8)p0->bF << 4;
        o->x10 = (s8)p0->bD << 4;
        o->x12 = (s8)p0->bE << 4;
        p0++;
        p1++;
        o++;
    }
    o++;
    o->px = (p0->x * inv + p1->x * frac) << 4;
    o->py = (p0->y * inv + p1->y * frac) << 4;
    o->pz = (p0->z * inv + p1->z * frac) << 4;
    o->xA = (s8)p0->b7 << 4;
    o->x8 = (s8)p0->bF << 4;
    D_800F0F42 = p0->bE;
    D_800F0F41 = p0->b9;
    D_800F0F40 = p0->bB;
    goal_net_replay_set(p0->bC);
    D_800FBE4C = p0->flags;
    p0++;
    D_800FC388[0] = p0->x;
    D_800FC388[1] = p0->y;
    D_800FC388[2] = p0->z;
    D_800FC1BC[0] = (s8)p0->b7 | (p0->flags << 8);
    D_800FC1BC[1] = p0->b9 | (p0->b8 << 8);
    D_80102850[3] = p0->bA;
    D_80102850[9] = p0->bB;
    D_800FC1C0[0] = p0->bC;
    D_800FC1C0[1] = p0->bD;
    D_800FC1C2[0] = p0->bE;
    D_800FC1C2[1] = p0->bF;
}
