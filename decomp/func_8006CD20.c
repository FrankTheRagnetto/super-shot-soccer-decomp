/* fx29_keeper_model_draw - Draws, each frame, a waving 3D model in front of the goalkeeper who is doing special kind 29, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    void *super;
    u32 pad;
} GsCOORDINATE2;
typedef struct {
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
    u32 pad;
} Model;
typedef struct Obj {
    u8 pad00[0x0A];
    u16 unk0A;
    u8 pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;
typedef struct {
    s32 unk0;
    s32 px;
    s32 py;
    s32 pz;
    s32 pad10;
    SVECTOR rot;
    u16 cnt;
    u8 i1E;
    u8 i1F;
} Thing;
typedef struct {
    u16 start;
    u16 len;
    s16 dx;
    s16 dy;
    s16 dz;
} Anim;
extern Anim D_800D5254[];
extern Obj D_800F7D28;
extern Obj D_800F8828;
extern Model D_80102CB8[];
extern GsCOORDINATE2 D_80102EB8[];
extern s32 D_800F7C98;
extern GsOT D_800ECE48[];
extern s32 D_800E9628;
u8 func_80026070();
void func_8005982C(u16 *, u8);
s32 func_800598AC(u8);
void func_8008B43C(void *, void *);
int func_8008BD3C();
int rcos_v3();
int rsin();
void func_80075EBC();
void func_8008A9BC();
void func_800ACA88();
void func_800AD848();
void func_800AC028();
void func_800ABFF8();
void func_800AE4D8();

s32 func_8006CD20(Thing *m, u8 a, u8 id) {
    MATRIX ls;
    MATRIX lw;
    s32 pad[18];
    Anim *t;
    Model *obj;
    Obj *src;

    t = &D_800D5254[a];
    obj = &D_80102CB8[m->i1E];
    if (m->i1F >= 11) {
        src = &D_800F8828;
    } else {
        src = &D_800F7D28;
    }
    if (m->cnt >= t->start + t->len) {
        return 1;
    }
    if (m->cnt >= t->start) {
        m->rot.vx = 0;
        m->rot.vy = src->unk0A;
        m->rot.vz = 0;
        if (func_80026070(m->i1F) == 0) {
            m->px = (src->x >> 12) + ((rcos_v3(m->rot.vy) * 500) >> 12) + t->dx;
            m->pz = (src->y >> 12) - ((rsin(m->rot.vy) * 500) >> 12) + t->dz;
            m->py = (-src->z >> 12) - t->dy;
            } else {
            m->px = (src->x >> 12) + ((rcos_v3(m->rot.vy) * 500) >> 12) - t->dx;
            m->pz = (src->y >> 12) - ((rsin(m->rot.vy) * 500) >> 12) - t->dz;
            m->py = (-src->z >> 12) - t->dy;
        }
        func_8008BD3C(1);
        func_80075EBC(&D_80102EB8[m->i1E].coord, &m->px);
        func_8008B43C(&m->rot, &D_80102EB8[m->i1E]);
        D_80102EB8[m->i1E].flg = 0;
        if (func_800598AC(id) == 0) {
            func_8008A9BC();
        }
        func_800ACA88(&D_800F7C98);
        func_800AD848(obj->coord2, &lw, &ls);
        func_800AC028(&lw);
        func_800ABFF8(&ls);
        func_800AE4D8(obj, &D_800ECE48[D_800E9628], 3, m->unk0);
        func_8008BD3C(0);
        func_8005982C(&m->cnt, id);
        return 0;
    }
    func_8005982C(&m->cnt, id);
    return 0;
}
