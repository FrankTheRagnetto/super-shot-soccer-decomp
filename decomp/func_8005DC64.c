/* shotfx_launch_model_draw - Draws, each frame, a 3D shape with a moving picture that stays at the spot the ball left from, turned the way the shooter faces and tilted along the ball's first movement (special-shot kinds 0 and 1), and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s16 x, y, w, h; } RECT;

typedef struct Obj {
    u8  pad00[0x0A];
    u16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    u8  pad24[0x100 - 0x24];
} Obj;

typedef struct {
    MATRIX *m;
    s32 px;
    s32 py;
    s32 pz;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 pad1C;
    SVECTOR rot;
    RECT r;
    u16 tick;
    u16 frame;
    u16 cnt;
    u8 state;
    u8 id;
} Wk;

typedef struct {
    u8 n;
    u8 dur[7];
    s16 x;
    s16 y;
    RECT rects[1];
} Anim;

typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
} Ent;

typedef struct {
    u8 pad[8];
    s32 v;
    u8 pad2[0x18 - 0xC];
} Tab;

extern Ent D_800D45F4[];
extern s32 D_800E9628;
extern Tab D_800EC480[];
extern Tab D_800EC4F8[];
extern u8 D_800ECE78[][0x2000];
extern Obj D_800F7D28[];
extern MATRIX D_800FBE18;

void func_8005982C(u16 *, u8);
s32 func_800598AC(u8);
Anim *func_80071C5C(int);
int func_80075D48();
int SquareRoot12_v3();
int ratan2_v4();
int MoveImage_v3();
int func_800A0F88();
int RotMatrixYXZ_gte();
int func_80075EBC();
int func_80075F1C();
int func_80075ED8();
int DrawSync_v2();
int func_8001C0D0();

int func_8005DC64(Wk *w, u8 idx, u8 side) {
    VECTOR v;
    DVECTOR off;
    Ent *e;
    Anim *an;
    Obj *ball;
    Obj *o;
    u8 *buf;
    Tab *tb;
    s32 s;
    s32 i;
    s32 r;

    e = &D_800D45F4[idx];
    an = func_80071C5C(e->c);
    ball = &D_800F7D28[23];
    o = &D_800F7D28[w->id];
    buf = D_800ECE78[D_800E9628];
    if (w->cnt >= e->a + e->b) {
        return 1;
    }
    if (e->a < w->cnt) {
        s = w->state;
        if ((u8)s == 0) {
            w->dx = -ball->x;
            w->dy = ball->z;
            w->dz = -ball->y;
            w->rot.vx = 0;
            w->rot.vy = o->unk0A;
            w->rot.vz = 0;
            w->state = s + 1;
            func_8005982C(&w->cnt, side);
            return 0;
        }
        if ((u8)s == 1) {
            w->dx += ball->x;
            w->dy -= ball->z;
            w->dz += ball->y;
            r = func_80075D48(w->dx, w->dz);
            r = SquareRoot12_v3(r);
            r = ratan2_v4(r, w->dy);
            w->rot.vx = 0x400 - r;
            w->rot.vy = o->unk0A;
            w->rot.vz = 0;
            w->px = ball->x;
            w->py = ball->y;
            w->pz = ball->z;
            w->state++;
        }
    } else {
        w->dx = -ball->x;
        w->dy = ball->z;
        w->dz = -ball->y;
        w->rot.vx = 0;
        w->rot.vy = o->unk0A;
        w->rot.vz = 0;
        w->state = 1;
        func_8005982C(&w->cnt, side);
            return 0;
    }
    if (side == 1) {
        off.vx = 0x300;
        off.vy = 0x100;
        tb = &D_800EC480[e->d];
    } else {
        off.vx = 0x340;
        off.vy = 0x100;
        tb = &D_800EC4F8[e->d];
    }
    if (func_800598AC(side) == 0) {
        w->r = an->rects[w->frame];
        w->r.x += off.vx;
        w->r.y += off.vy;
        MoveImage_v3(&w->r, an->x + off.vx, an->y + off.vy);
        if (++w->tick >= an->dur[w->frame]) {
            w->tick = 0;
            if (++w->frame >= an->n) {
                w->frame = 0;
            }
        }
    }
    func_800A0F88(w->m, 0, 0x20);
    for (i = 0; i < 3; i++) {
        w->m->m[i][i] = 0x1000;
    }
    v.vx = w->px >> 12;
    v.vy = (-w->pz >> 12) - 15;
    v.vz = w->py >> 12;
    RotMatrixYXZ_gte(&w->rot, w->m);
    func_80075EBC(w->m, &v);
    func_80075F1C(&D_800FBE18, w->m, w->m);
    func_80075ED8(w->m);
    DrawSync_v2(0);
    func_8001C0D0(buf, D_800E9628, tb->v, 0xB);
    func_8005982C(&w->cnt, side);
    return 0;
}
