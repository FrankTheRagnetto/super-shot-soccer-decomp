/* replay_record_frame - Every frame writes the position and pose of all 22 players and the ball, plus who has the ball and the special-shot effect state, into the action-replay recorder, keeping the last 120 frames (2 seconds). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[6];
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u8 pad0E[2];
    u16 unk10;
    u16 unk12;
    u8 pad14[4];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0x6E - 0x24];
    u16 unk6E;
    u8 unk70;
    u8 pad71[2];
    u8 unk73;
    u8 pad74[2];
    u16 unk76;
    u8 unk78;
    u8 unk79;
    u8 pad7A[0x100 - 0x7A];
} Obj;
typedef struct Rec {
    s16 x, y, z;
    u8 b6, b7, b8, b9, bA, bB, bC, bD, bE, bF;
} Rec;
typedef struct { s32 x, y, z; } Vec;
extern Obj D_800F7D28[];
extern u8 *D_800FBE70;
extern u16 D_800FBE5A;
extern u8 D_800FBE4E;
extern u8 D_800F0F42;
extern u8 D_800F0F41;
extern u8 D_800F0F40;
extern u8 D_800FC370;
extern Vec D_800FC388;
extern u8 D_80102850[];
extern u8 D_800FC374[];
int ball_is_in_net();
u16 special_fx_frame_get();

void replay_record_frame(void) {
    s32 f;
    u16 v;
    s32 i;
    Rec *r;
    Obj *o;

    o = D_800F7D28;
    r = (Rec *)(D_800FBE70 + (D_800FBE5A * 0x180 + 2));
    for (i = 0; i < 22; i++) {
        r->x = o->x >> 12;
        r->y = o->y >> 12;
        r->z = o->z >> 12;
        f = o->unk70 & 0x10;
        f |= (o->unk6E & 0x100) >> 2;
        f |= (o->unk76 & 0x100) >> 3;
        f |= (o->flags & 0x8400) >> 8;
        r->b6 = f;
        r->b8 = o->unk6E;
        r->bA = o->unk73;
        r->b9 = o->unk76;
        r->bB = o->unk78;
        r->bC = o->unk79;
        r->b7 = o->unk0A >> 4;
        r->bF = o->unk0C >> 4;
        r->bD = o->unk10 >> 4;
        r->bE = o->unk12 >> 4;
        o++;
        r++;
    }
    o++;
    r->x = o->x >> 12;
    r->y = o->y >> 12;
    r->z = o->z >> 12;
    r->b7 = o->unk0A >> 4;
    r->bF = o->unk08 >> 4;
    r->bE = D_800F0F42;
    r->b9 = D_800F0F41;
    r->bB = D_800F0F40;
    r->bC = ball_is_in_net();
    r->b6 = D_800FC370;
    r++;
    r->x = D_800FC388.x;
    r->y = D_800FC388.y;
    r->z = D_800FC388.z;
    v = special_fx_frame_get(1);
    r->b6 = v >> 8;
    r->b7 = v;
    v = special_fx_frame_get(2);
    r->b8 = v >> 8;
    r->b9 = v;
    r->bA = D_80102850[3];
    r->bB = D_80102850[9];
    r->bC = D_800FC374[2];
    r->bD = D_800FC374[5];
    r->bE = D_800FC374[1];
    r->bF = D_800FC374[4];
    D_800FBE5A++;
    if (D_800FBE5A >= 0x78) {
        D_800FBE5A = 0;
        D_800FBE4E = 1;
    }
}
