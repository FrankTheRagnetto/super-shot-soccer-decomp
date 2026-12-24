/* fx08_quad_gather_draw - Draws, each frame, four flat picture tiles on the grass that rush in from four sides and join under the team-mate receiving the special pass (kind 8), and says when they are finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } P3;
typedef struct { V3 v[13]; } Tbl;
typedef struct { s32 x, z; } XZ;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

typedef struct {
    u16 in;
    u16 hold;
    u16 out;
    u16 pad6;
    u16 scale;
    u8 size;
    u8 padB;
} Fx;

typedef struct {
    MATRIX *m0;
    MATRIX *m4;
    u8 pad8[8];
    POLY_FT4 prim[2][4];
    V3 p;
    V3 vel;
    u16 t;
} Ctx;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

extern Tbl D_80010EF4;
extern Fx D_800D5394[];
extern u32 D_800ECE78[][0x800];
extern s32 D_800E9628;
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
void special_pass_receiver_pos(void *);
void fx_timer_tick(u16 *, u8);
s32 screen_quad_visible(void *);
int memset();
int RotMatrixYXZ_gte();
int matrix_set_translation();
int matrix_position_get();
int point_project_to_screen();
int CompMatrix();

s32 fx08_quad_gather_draw(Ctx *arg0, u8 arg1, u8 arg2) {
    V3 vel;
    XZ p;
    VECTOR pos;
    VECTOR off;
    SVECTOR rot;
    MATRIX unused;
    P3 pts[4];
    VECTOR sxy;
    Tbl tbl;
    Fx *e;
    u32 *ot;
    s32 i;
    s32 j;
    s32 n;
    s32 z;

    tbl = D_80010EF4;
    e = &D_800D5394[arg1];
    ot = D_800ECE78[D_800E9628];
    special_pass_receiver_pos(&p);
    arg0->p.y = 0;
    arg0->p.y = 0;
    arg0->p.x = p.x >> 12;
    arg0->p.z = p.z >> 12;
    vel.x = tbl.v[5].x * e->scale;
    vel.y = tbl.v[5].y * e->scale;
    vel.z = tbl.v[5].z * e->scale;
    if (arg0->t >= e->in + e->hold + e->out) {
        return 1;
    }
    if (e->in + e->hold < arg0->t) {
    } else if (e->in < arg0->t) {
        n = (u16)(arg0->t - e->in);
        arg0->vel = vel;
        for (j = 0; j < n; j++) {
            arg0->vel.x = arg0->vel.x * 6 / 10;
            arg0->vel.y = arg0->vel.y * 6 / 10;
            arg0->vel.z = arg0->vel.z * 6 / 10;
        }
    } else {
        fx_timer_tick(&arg0->t, arg2);
        return 0;
    }
    for (i = 0; i < 4; i++) {
        rot.vx = 0;
        rot.vy = i << 10;
        rot.vz = 0;
        pos.vx = arg0->p.x;
        pos.vy = arg0->p.y;
        pos.vz = arg0->p.z;
        memset(arg0->m4, 0, 0x20);
        RotMatrixYXZ_gte(&rot, arg0->m4);
        matrix_set_translation(arg0->m4, &pos);
        for (j = 0; j < 4; j++) {
            off.vx = tbl.v[9 + j].x * e->size + arg0->vel.x;
            off.vy = tbl.v[9 + j].y * e->size + arg0->vel.y;
            off.vz = tbl.v[9 + j].z * e->size + arg0->vel.z;
            memset(arg0->m0, 0, 0x20);
            matrix_set_translation(arg0->m0, &off);
            CompMatrix(arg0->m4, arg0->m0, arg0->m0);
            CompMatrix(&D_800FBE18, arg0->m0, arg0->m0);
            matrix_position_get(arg0->m0, &sxy);
            point_project_to_screen(&sxy, &pts[j], D_800F0FA8);
        }
        if (screen_quad_visible(pts)) {
            arg0->prim[D_800E9628][i].x0 = pts[0].x;
            arg0->prim[D_800E9628][i].y0 = pts[0].y;
            arg0->prim[D_800E9628][i].x1 = pts[1].x;
            arg0->prim[D_800E9628][i].y1 = pts[1].y;
            arg0->prim[D_800E9628][i].x2 = pts[2].x;
            arg0->prim[D_800E9628][i].y2 = pts[2].y;
            arg0->prim[D_800E9628][i].x3 = pts[3].x;
            arg0->prim[D_800E9628][i].y3 = pts[3].y;
            z = ((pts[1].z + pts[2].z) >> 6) - 1;
            if (z >= 0) {
                addPrim(&ot[z], &arg0->prim[D_800E9628][i]);
            }
        }
    }
    fx_timer_tick(&arg0->t, arg2);
    return 0;
}
