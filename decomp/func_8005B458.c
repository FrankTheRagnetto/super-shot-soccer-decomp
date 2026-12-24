/* shotfx_ball_follow_model_draw - Draws, each frame, a 3D shape with a moving picture on the ball, tilted along the way the ball is flying, during special-shot kind 0, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 unk0; MATRIX *m0; MATRIX *m1; VECTOR cur; VECTOR prev; SVECTOR r; RECT rect; u16 tick; u16 frame; u16 cnt; } Thing;
typedef struct { u16 start; u16 len; u16 a; u16 pad6; u16 b; u16 padA; u16 c; u16 padE; u8 anim; u8 idx; u8 pad12[2]; } Ent14;
typedef struct { s32 a; s32 b; s32 c; s32 d[3]; } Ent18;
typedef struct { u8 n; u8 dur[7]; s16 x; s16 y; RECT fr[1]; } Anim;
typedef struct { u8 pad[0xA]; s16 unk0A; u8 pad2[0x18 - 0xC]; s32 x; s32 y; s32 z; u8 pad3[0x100 - 0x24]; } Obj;

extern Ent14 D_800D4600[];
extern Ent18 D_800EC480[];
extern Ent18 D_800EC4F8[];
extern s32 D_800E9628;
extern u8 D_800ECE78[];
extern MATRIX D_800FBE18;
extern Obj D_800F9428;

void matrix_set_translation();
void RotMatrixYXZ_gte();
void memset();
void matrix_compose_gte();
void gte_set_matrix();
void model_draw_all();
void fx_timer_tick();
int special_fx_is_frozen();
Anim *fx_anim_record_get();
int MoveImage_v3();
void DrawSync_v2();
int SquareRoot0_v3();
int ratan2_v4();

s32 shotfx_ball_follow_model_draw(Thing *p, u8 arg1, u8 arg2) {
    Ent14 *e;
    u8 *buf;
    Ent18 *t;
    Anim *a;
    VECTOR d;
    VECTOR v;
    SVECTOR unk30;
    RECT pos;
    MATRIX unk40;
    VECTOR unk60;
    s32 n;
    Obj *o;

    e = &D_800D4600[arg1];
    a = fx_anim_record_get(e->anim);
    o = &D_800F9428;
    if (arg2 == 1) {
        pos.x = 0x300;
        pos.y = 0x100;
        t = &D_800EC480[e->idx];
    } else {
        pos.x = 0x340;
        pos.y = 0x100;
        t = &D_800EC4F8[e->idx];
    }
    pos.h = 0;
    pos.w = 0;
    if (p->cnt >= e->start + e->len) {
        return 1;
    }
    if (p->cnt < e->start) {
        fx_timer_tick(&p->cnt, arg2);
        p->prev.vx = o->x >> 12;
        p->prev.vy = -o->z >> 12;
        p->prev.vz = o->y >> 12;
        return 0;
    }
    {
        fx_timer_tick(&p->cnt, arg2);
        if (special_fx_is_frozen(arg2) == 0) {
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
        buf = D_800ECE78 + (D_800E9628 << 13);
        p->cur.vx = o->x >> 12;
        d.vx = p->cur.vx - p->prev.vx;
        p->cur.vy = (-o->z >> 12) - 0xF;
        d.vy = p->cur.vy - p->prev.vy;
        p->cur.vz = o->y >> 12;
        d.vz = p->cur.vz - p->prev.vz;
        memset(p->m0, 0, 0x20);
        p->m0->m[0][0] = e->a;
        p->m0->m[1][1] = e->b;
        p->m0->m[2][2] = e->c;
        v.vx = p->prev.vx;
        v.vy = p->prev.vy;
        v.vz = p->prev.vz;
        matrix_set_translation(p->m1, &v);
        n = d.vx * d.vx + d.vz * d.vz;
        if (n != 0) {
            p->r.vx = ratan2_v4(d.vy, SquareRoot0_v3(n));
        }
        p->r.vy = o->unk0A;
        p->r.vz = 0;
        p->prev = p->cur;
        RotMatrixYXZ_gte(&p->r, p->m1);
        matrix_compose_gte(p->m1, p->m0, p->m1);
        matrix_compose_gte(&D_800FBE18, p->m1, p->m1);
        gte_set_matrix(p->m1);
        DrawSync_v2(0);
        model_draw_all(buf, D_800E9628, t->c, 0xB);
    }
    return 0;
}
