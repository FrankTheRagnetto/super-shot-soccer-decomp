/* shotfx_run_streak_draw - Draws, each frame, the upright streak stretching from the spot where the player started to where he is now (special moves 17 and 22), and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 x, y, z; } Pos;
typedef struct { s16 x, y, z; } Scr;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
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
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;
typedef struct SpriteFrame {
    u32 attribute;
    u16 w, h, clut_x, clut_y, mx, my;
    u8 u, v;
    u8 pad12[2];
} SpriteFrame;
typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    VECTOR *v;
    SVECTOR *rot;
    VECTOR *out;
    MATRIX mat;
    VECTOR pts[4];
    POLY_FT4 poly[2];
    u16 timer;
    u8 obj;
} W;
typedef struct { u16 a, len, frame, pad; } E;
typedef struct {
    u8 pad0[0x0A];
    s16 unk0A;
    u8 pad0C[0x18 - 0x0C];
    s32 x, y, z;
    u8 pad24[0x64 - 0x24];
    s32 unk64;
    u8 pad68[0x100 - 0x68];
} Obj;

extern E D_800D4B64[];
extern SpriteFrame D_800D5CC8[];
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
extern Obj D_800F7D28[];
extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;

void fx_timer_tick(u16 *, u8);
void fx_sprite_from_def();
s32 screen_quad_visible(u16 *);
int fixed_mul();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void RotMatrixYXZ_gte();

s32 shotfx_run_streak_draw(W *w, u8 id, u8 arg2) {
    MATRIX unused;
    Pos v;
    s32 pad[2];
    GsSPRITE spr;
    Scr scr[4];
    E *e;
    Obj *o;
    u32 *ot;
    s32 i;
    s32 z;

    e = &D_800D4B64[id];
    o = &D_800F7D28[w->obj];
    ot = D_800ECE78[D_800E9628];
    fx_sprite_from_def(&spr, &D_800D5CC8[e->frame], arg2);
    if (w->timer >= e->a + e->len) {
        return 1;
    }
    if (w->timer < e->a) {
        fx_timer_tick(&w->timer, arg2);
        return 0;
    }
    w->pts[0].vx = o->x >> 12;
    w->pts[0].vy = -o->z >> 12;
    w->pts[0].vz = o->y >> 12;
    w->pts[1] = w->pts[0];
    w->pts[1].vy -= fixed_mul(0xFC962, o->unk64) >> 12;
    v.x = 0;
    v.y = 0;
    v.z = 10;
    w->rot->vx = 0;
    w->rot->vy = o->unk0A;
    w->rot->vz = 0;
    *w->m2 = w->mat;
    matrix_set_translation(w->m2, &v);
    *w->m1 = D_800FBE18;
    for (i = 0; i < 4; i++) {
        *w->v = w->pts[i];
        *w->m0 = w->mat;
        matrix_set_translation(w->m0, w->v);
        RotMatrixYXZ_gte(w->rot, w->m0);
        matrix_compose_gte(w->m0, w->m2, w->m0);
        matrix_compose_gte(w->m1, w->m0, w->m0);
        matrix_position_get(w->m0, w->out);
        point_project_to_screen(w->out, &scr[i], D_800F0FA8);
    }
    if (screen_quad_visible((u16 *)scr)) {
        w->poly[D_800E9628].x0 = scr[0].x;
        w->poly[D_800E9628].y0 = scr[0].y;
        w->poly[D_800E9628].x1 = scr[1].x;
        w->poly[D_800E9628].y1 = scr[1].y;
        w->poly[D_800E9628].x2 = scr[2].x;
        w->poly[D_800E9628].y2 = scr[2].y;
        w->poly[D_800E9628].x3 = scr[3].x;
        w->poly[D_800E9628].y3 = scr[3].y;
        w->poly[D_800E9628].u0 = w->poly[D_800E9628].u1 = spr.u + (spr.w - 1) * (w->timer - e->a) / e->len;
        z = scr[0].z >> 5;
        if (z >= 0) {
            ((P_TAG *)&w->poly[D_800E9628])->addr = ((P_TAG *)&ot[z])->addr;
            ((P_TAG *)&ot[z])->addr = (u32)&w->poly[D_800E9628];
        }
    }
    fx_timer_tick(&w->timer, arg2);
    return 0;
}
