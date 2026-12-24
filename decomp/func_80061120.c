/* shotfx_target_model_draw - Draws, each frame, the 3D shape of a special-shot effect that sits on the spot the move is aimed at, animating its picture, and says when it has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s16 x, y; } DV;
typedef struct { MATRIX *m0; MATRIX *m1; VECTOR *vp; RECT rect; u16 cnt; u16 tick; u16 frame; } Thing;
typedef struct { u16 start; u16 len; u8 idx; u8 anim; u8 flag; } Ent8;
typedef struct { s32 a; s32 b; s32 c; s32 d[3]; } Ent18;
typedef struct { u8 n; u8 dur[7]; s16 x; s16 y; RECT fr[1]; } Anim;

extern Ent8 D_800D4984[];
extern Ent18 D_800EC480[];
extern Ent18 D_800EC4F8[];
extern s32 D_800E9628;
extern u8 D_800ECE78[];
extern MATRIX D_800FBE18;
extern VECTOR D_800FC388;

int matrix_set_translation();
int RotMatrixYXZ_gte();
int memset();
int matrix_compose_gte();
int gte_set_matrix();
int model_draw_all();
int fx_timer_tick();
int special_fx_is_frozen();
Anim *fx_anim_record_get();
int MoveImage_v3();
int DrawSync_v2();

s32 shotfx_target_model_draw(Thing *p, u8 arg1, u8 arg2) {
    Ent8 *e;
    u8 *buf;
    Ent18 *t;
    Anim *a;
    SVECTOR r;
    DV pos;
    s32 i;

    e = &D_800D4984[arg1];
    buf = D_800ECE78 + (D_800E9628 << 13);
    if (arg2 == 1) {
        pos.x = 0x300;
        pos.y = 0x100;
        t = &D_800EC480[e->idx];
    } else {
        pos.x = 0x340;
        pos.y = 0x100;
        t = &D_800EC4F8[e->idx];
    }
    a = fx_anim_record_get(e->anim);
    if (p->cnt >= e->start + e->len) {
        return 1;
    }
    if (p->cnt > e->start) {
    } else if (p->cnt == e->start) {
        p->vp->vx = D_800FC388.vx >> 12;
        p->vp->vy = -D_800FC388.vz >> 12;
        p->vp->vz = D_800FC388.vy >> 12;
    } else {
        fx_timer_tick(&p->cnt, arg2);
        return 0;
    }
    if (e->flag != 0 && special_fx_is_frozen(arg2) == 0) {
        p->rect = a->fr[p->frame];
        p->rect.x += pos.x;
        p->rect.y += pos.y;
        MoveImage_v3(&p->rect, a->x + pos.x, a->y + pos.y);
        if (++p->tick >= a->dur[p->frame]) {
            p->tick = 0;
            if (++p->frame >= a->n) {
                p->frame = 0;
            }
        }
    }
    p->vp->vx = D_800FC388.vx >> 12;
    p->vp->vy = -D_800FC388.vz >> 12;
    p->vp->vz = D_800FC388.vy >> 12;
    memset(p->m0, 0, 0x20);
    memset(p->m1, 0, 0x20);
    for (i = 0; i < 3; i++) {
        p->m0->m[i][i] = 0x1000;
        p->m1->m[i][i] = 0x1000;
    }
    r.vx = 0;
    r.vy = 0x400;
    r.vz = 0;
    matrix_set_translation(p->m0, p->vp);
    RotMatrixYXZ_gte(&r, p->m0);
    matrix_compose_gte(p->m0, p->m1, p->m0);
    matrix_compose_gte(&D_800FBE18, p->m0, p->m0);
    gte_set_matrix(p->m0);
    DrawSync_v2(0);
    model_draw_all(buf, D_800E9628, t->c, 0xB);
    fx_timer_tick(&p->cnt, arg2);
    return 0;
}
