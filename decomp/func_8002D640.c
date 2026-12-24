/* match_state_save - Saves the positions and states of the 22 players and the ball, plus ball owner, controlled players and running special shots, so the match can be put back exactly after a pause or replay. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  pad02[0x0A - 0x02];
    u16 unk0A;
    u16 unk0C;
    u8  pad0E[0x10 - 0x0E];
    u16 unk10;
    u16 unk12;
    u8  pad14[0x18 - 0x14];
    s32 x;
    s32 y;
    s32 z;
    u8  pad24[0x6E - 0x24];
    u16 unk6E;
    u8  unk70;
    u8  pad71;
    u16 unk72;
    u8  pad74[0x76 - 0x74];
    u16 unk76;
    u8  unk78;
    u8  unk79;
    u8  pad7A[0x100 - 0x7A];
} Obj;

typedef struct SaveObj {
    u16 flags;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 pad0A;
    s32 x;
    s32 y;
    s32 z;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u8  unk1E;
    u8  unk1F;
    u8  unk20;
    u8  pad21[3];
} SaveObj;

typedef struct Trio {
    u8 a;
    u8 b;
    u8 c;
} Trio;

typedef struct Vec3 {
    s32 v[3];
} Vec3;

extern Obj D_800F7D28[24];
extern SaveObj D_800FBE80[23];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F0F41;
extern u8 D_800F0F40;
extern u8 D_800F0FAD;
extern u8 D_800F0FAC;
extern u8 D_800FBE56;
extern u8 D_800FBE55;
extern u8 D_800FBE6C;
extern u8 D_800FC1DD;
extern u8 D_800FBE74;
extern u8 D_800FC1DF;
extern Vec3 D_800FBE60;
extern Vec3 D_800FC388;
extern u8 D_800FBE78[8];
extern Trio D_800FC374[2];
extern u8 D_80102850[];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800FBE5D;
extern u8 D_800FBE5E;

void match_state_save(void) {
    Obj *obj;
    SaveObj *dst;
    s32 i;
    u8 c;
    u8 d;

    obj = D_800F7D28;
    dst = D_800FBE80;
    i = 0;
    c = D_800E974C;
    d = D_800E974D;
    D_800E974C = D_800E974D = 0x17;
    D_800FBE56 = D_800F0F42;
    D_800FBE55 = D_800F0EE5;
    D_800FBE6C = D_800F0F41;
    D_800FC1DD = D_800F0F40;
    D_800FBE74 = D_800F0FAD;
    D_800FC1DF = D_800F0FAC;
    D_800FBE5D = c;
    D_800FBE5E = d;
    D_800FBE60 = D_800FC388;
    D_800FBE78[0] = D_800FC374[0].c;
    D_800FBE78[1] = D_800FC374[1].c;
    D_800FBE78[2] = D_800FC374[0].a;
    D_800FBE78[3] = D_800FC374[1].a;
    D_800FBE78[4] = D_800FC374[0].b;
    D_800FBE78[5] = D_800FC374[1].b;
    D_800FBE78[6] = D_80102850[3];
    D_800FBE78[7] = D_80102850[9];
    do {
        if (i == 22) {
            obj++;
        }
        dst->flags = obj->flags;
        dst->unk02 = obj->unk0A;
        dst->unk04 = obj->unk0C;
        dst->unk06 = obj->unk10;
        dst->unk08 = obj->unk12;
        dst->x = obj->x;
        dst->y = obj->y;
        dst->z = obj->z;
        dst->unk18 = obj->unk6E;
        dst->unk1A = obj->unk72;
        dst->unk1C = obj->unk76;
        dst->unk1E = obj->unk70;
        dst->unk1F = obj->unk78;
        dst->unk20 = obj->unk79;
        obj++;
        i++;
        dst++;
    } while (i < 23);
}
