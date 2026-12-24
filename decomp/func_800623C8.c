/* fx_model_piece_draw - Draws, each frame, the 3D piece of special-shot effect kind 1 that comes from far off to a fixed place in front of the ball, on the side the shooter faces, then ripples there until its time is up. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz; } VEC3;
typedef struct { s16 vx, vy, vz; } SVEC3;
typedef struct GsCOORD2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORD2 *super;
    struct GsCOORD2 *sub;
} GsCOORD2;
typedef struct { u32 attribute; GsCOORD2 *coord2; u32 *tmd; u32 id; u32 pad; } Obj14;
typedef struct { u16 a, b, c, d; } Phase;
typedef struct { u32 len; void *org; u32 offset; u32 point; void *tag; } GsOT;

typedef struct Obj {
    u8 pad00[0x0A];
    s16 unk0A;
    u8 pad0C[0x18 - 0x0C];
    s32 x; s32 y; s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;

typedef struct Model {
    s32 unk00;
    u8 pad04[0x54 - 0x04];
    VEC3 pos;
    u8 pad60[0x64 - 0x60];
    SVEC3 rot;
    u8 pad6A[0x6C - 0x6A];
    struct { u16 timer; u8 idx; u8 who; } a;
} Model;

extern s32 D_800F7C98;
void func_8005982C(u16 *, u8);
s32 func_800598AC(u8);
void func_8008B43C(void *, void *);
int func_8008BD3C();
void func_80062768();
void func_8008AC98();
void func_8008A9BC();
void func_80075EBC();
void func_800ACA88();
void func_800AD848();
void func_800AC028();
void func_800ABFF8();
void func_800AE4D8();
int rsin();
int rcos_v3();

extern Phase D_800D4A24[];
extern Obj14 D_80102CB8[];
extern GsCOORD2 D_80102EB8[];
extern Obj D_800F7D28[24];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];

s32 func_800623C8(Model *m, u8 arg1, u8 arg2) {
    MATRIX ls;
    MATRIX lw;
    s32 pad[18];
    Phase *t;
    Obj14 *o;
    s32 s;
    s32 d;
    s32 r;

    t = &D_800D4A24[arg1];
    o = &D_80102CB8[m->a.idx];
    if (m->a.timer >= t->a + t->c + t->d) {
        func_80062768();
        return 1;
    }
    if (m->a.timer >= t->a + t->b + t->c) {
    } else if (m->a.timer >= t->a + t->b) {{
            m->rot.vx = 0;
            m->rot.vy = D_800F7D28[m->a.who].unk0A + 0x400;
            m->rot.vz = 0;
            m->pos.vx = (D_800F7D28[23].x >> 12) + (rcos_v3(m->rot.vy) * 500 >> 12);
            m->pos.vy = (-D_800F7D28[23].z >> 12) - 300;
            m->pos.vz = (D_800F7D28[23].y >> 12) - (rsin(m->rot.vy) * 500 >> 12);
        }} else if (m->a.timer >= t->a) {{
            func_8008AC98();
            m->rot.vx = 0;
            m->rot.vy = D_800F7D28[m->a.who].unk0A + 0x400;
            m->rot.vz = 0;
            if (t->c != 0) {
                s = ((t->b - (m->a.timer - t->a)) * 10000) / t->c;
            } else {
                s = 0;
            }
            r = rcos_v3(m->rot.vy);
            d = s + 500;
            m->pos.vx = (D_800F7D28[23].x >> 12) + (d * r >> 12);
            m->pos.vy = (-D_800F7D28[23].z >> 12) - 300;
            d *= rsin(m->rot.vy);
            d >>= 12;
            m->pos.vz = (D_800F7D28[23].y >> 12) - d;
        }} else {
        func_8005982C(&m->a.timer, arg2);
        return 0;
    }
    func_8008BD3C(1);
    func_80075EBC(&D_80102EB8[m->a.idx].coord, &m->pos);
    func_8008B43C(&m->rot, &D_80102EB8[m->a.idx]);
    D_80102EB8[m->a.idx].flg = 0;
    if (m->a.timer >= t->a + t->b + t->c) {
        if (func_800598AC(arg2) == 0) func_8008A9BC();
    }
    func_800ACA88(&D_800F7C98);
    func_800AD848(o->coord2, &lw, &ls);
    func_800AC028(&lw);
    func_800ABFF8(&ls);
    func_800AE4D8(o, &D_800ECE48[D_800E9628], 3, m->unk00);
    func_8008BD3C(0);
    func_80062768();
    func_8005982C(&m->a.timer, arg2);
    return 0;
}
