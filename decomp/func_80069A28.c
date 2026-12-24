/* fx_ground_disc_draw - Draws, each frame, a flat picture on the grass that grows outward around the player or the ball and then stays at full size while following him or it, and says when it is finished. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: Five of the six `arg0->f176 = 0;` in a row near the end. One is real, the other five repeat it and the compiler throws them away.
   Why: Without them 358 of the 375 words come out identical. The order of the stack places follows the size of an internal table of gcc, which is half the number of instructions after its first pass: the natural C has 355 instructions and the original order only comes out with 360 to 367 (about 1,700 natural variants tried). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y, z; } SV3;
typedef struct { s16 x, z; } Pt;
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
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
typedef struct {
    u16 a, b, c;
    u16 frame;
    u16 e;
    u8 flag;
    u8 padB;
} Entry;
typedef struct {
    u8 pad[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;
typedef struct {
    MATRIX *m0;
    MATRIX *m4;
    VECTOR *v8;
    MATRIX *mC;
    MATRIX m;
    POLY_FT4 poly[2][4];
    u8 pad170[4];
    s16 f174;
    s16 f176;
    s16 f178;
    u16 f17A;
    u8 pad17C[2];
    u8 f17E;
} Thing;

extern Entry D_800D50B0[];
extern Obj D_800F7D28[];
extern Obj D_800F9428;
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
int screen_quad_visible();
void fx_timer_tick();

s32 fx_ground_disc_draw(Thing *arg0, u8 arg1, u8 arg2) {
    SV3 out[9];
    SV3 quad[4];
    Pt g[9];
    u8 idx[4][4];
    Entry *tab;
    Obj *src;
    u32 *ot;
    s32 i;
    s16 k;
    u16 cur;
    u16 d;

    tab = &D_800D50B0[arg1];
    ot = D_800ECE78[D_800E9628];
    if (tab->flag != 0) {
        src = &D_800F7D28[arg0->f17E];
    } else {
        src = &D_800F9428;
    }
    cur = arg0->f17A;
    if (cur >= tab->a + tab->b + tab->c) {
        return 1;
    } else if (cur >= tab->a + tab->b) {
        k = tab->e;
    } else if (cur < tab->a) {
        arg0->f174 = src->x >> 12;
        arg0->f176 = 0;
        arg0->f178 = src->y >> 12;
        fx_timer_tick(&arg0->f17A, arg2);
        return 0;
    } else {
        d = cur - tab->a;
        k = tab->e * d / tab->b;
    }
    for (i = 0; i < 3; i++) {
        g[i * 3].x = arg0->f174 - k;
        g[i * 3 + 1].x = arg0->f174;
        g[i * 3 + 2].x = arg0->f174 + k;
        g[i].z = arg0->f178 - k;
        g[i + 3].z = arg0->f178;
        g[i + 6].z = arg0->f178 + k;
    }
    *arg0->m4 = D_800FBE18;
    *arg0->m0 = arg0->m;
    for (i = 0; i < 9; i++) {
        arg0->v8->vx = g[i].x;
        arg0->v8->vy = 0;
        arg0->v8->vz = g[i].z;
        matrix_set_translation(arg0->m0, arg0->v8);
        matrix_compose_gte(arg0->m4, arg0->m0, arg0->m0);
        matrix_position_get(arg0->m0, arg0->mC);
        point_project_to_screen(arg0->mC, &out[i], D_800F0FA8);
    }
    idx[0][0] = 1;
    idx[0][1] = 0;
    idx[0][2] = 4;
    idx[0][3] = 3;
    idx[1][0] = 5;
    idx[1][1] = 2;
    idx[1][2] = 4;
    idx[1][3] = 1;
    idx[2][0] = 7;
    idx[2][1] = 8;
    idx[2][2] = 4;
    idx[2][3] = 5;
    idx[3][0] = 3;
    idx[3][1] = 6;
    idx[3][2] = 4;
    idx[3][3] = 7;
    for (i = 0; i < 4; i++) {
        arg0->poly[D_800E9628][i].x0 = out[idx[i][0]].x;
        arg0->poly[D_800E9628][i].y0 = out[idx[i][0]].y;
        arg0->poly[D_800E9628][i].x1 = out[idx[i][1]].x;
        arg0->poly[D_800E9628][i].y1 = out[idx[i][1]].y;
        arg0->poly[D_800E9628][i].x2 = out[idx[i][2]].x;
        arg0->poly[D_800E9628][i].y2 = out[idx[i][2]].y;
        arg0->poly[D_800E9628][i].x3 = out[idx[i][3]].x;
        arg0->poly[D_800E9628][i].y3 = out[idx[i][3]].y;
        arg0->poly[D_800E9628][i].r0 = arg0->poly[D_800E9628][i].g0 = arg0->poly[D_800E9628][i].b0 = 0xFF;
        quad[0].x = arg0->poly[D_800E9628][i].x0;
        quad[0].y = arg0->poly[D_800E9628][i].y0;
        quad[1].x = arg0->poly[D_800E9628][i].x1;
        quad[1].y = arg0->poly[D_800E9628][i].y1;
        quad[2].x = arg0->poly[D_800E9628][i].x2;
        quad[2].y = arg0->poly[D_800E9628][i].y2;
        quad[3].x = arg0->poly[D_800E9628][i].x3;
        quad[3].y = arg0->poly[D_800E9628][i].y3;
        if (screen_quad_visible(quad) != 0) {
            addPrim(&ot[0x7FF], &arg0->poly[D_800E9628][i]);
        }
    }
    arg0->f174 = src->x >> 12;
    arg0->f176 = 0;
    arg0->f176 = 0;
    arg0->f176 = 0;
    arg0->f176 = 0;
    arg0->f176 = 0;
    arg0->f176 = 0;
    arg0->f178 = src->y >> 12;
    fx_timer_tick(&arg0->f17A, arg2);
    return 0;
}
