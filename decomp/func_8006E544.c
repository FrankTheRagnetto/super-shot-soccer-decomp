/* fx08_model_to_receiver_draw - Draws, each frame, a 3D shape at the passer of the special pass (kind 8), turned toward the team-mate who will receive the ball, with a moving picture on its surface. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
/* proven where DEFINED, not always right for this caller (Z1 2/12): result used -> `int f();`; a narrow (s16/u8) argument the target does not extend -> no prototype; a scalar here may be indexed as an array */
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z;
    u8 pad24[0x100 - 0x24];
} Obj;
extern Obj D_800F7D28[24];
typedef struct {
    u16 a; u16 b; u16 c; u8 idx; u8 flag7; u8 img; u8 flag9; u16 padA;
    s32 ty; s32 tz; s32 r0a; s32 r0b; s32 r0c; s32 r1a; s32 r1b; s32 r1c;
} Tbl;
extern Tbl D_800D5310[];
typedef struct { s32 u0; s32 u4; s32 u8_; s32 pad[3]; } Q;
extern Q D_800EC480[];
extern Q D_800EC4F8[];
extern u8 D_800ECE78[][0x2000];
extern s32 D_800E9628;
extern MATRIX D_800FBE18;
typedef struct { u8 n; u8 dur[7]; s16 x; s16 y; RECT r[1]; } Img;
typedef struct {
    MATRIX *m0; MATRIX *m1; MATRIX *m2; MATRIX *m3; VECTOR *vec; SVECTOR *sv;
    s32 u18; RECT rect; MATRIX mat;
    u8 pad44[0x56 - 0x44];
    u16 tick; u16 frame; u16 cnt; u8 who;
} Ent;
typedef struct { s32 x, y; } Pos;
void special_pass_receiver_pos(void *);
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
Img *fx_anim_record_get(int);
int ratan2_v4();
int MoveImage_v3();
int DrawSync_v2();
int RotMatrixYXZ_gte();
int matrix_set_translation();
int matrix_compose_gte();
int gte_set_matrix();
int model_draw_all();
int model_draw_all_alt();

s32 fx08_model_to_receiver_draw(Ent *e, u8 sel, u8 side)
{
    s32 pad[12];
    s16 off[2];
    Pos v;
    Tbl *t = &D_800D5310[sel];
    Obj *p = &D_800F7D28[e->who];
    u8 *buf = D_800ECE78[D_800E9628];
    Q *q;
    Img *img;
    u32 a;
    s32 s;
    u16 cnt;
    s16 i;
    s32 rx, ry, rz;
    s32 ang;

    if (side == 1) {
        off[0] = 0x300;
        off[1] = 0x100;
        q = &D_800EC480[t->idx];
    } else {
        off[0] = 0x340;
        off[1] = 0x100;
        q = &D_800EC4F8[t->idx];
    }
    img = fx_anim_record_get(t->img);
    a = t->a;
    s = a + t->b;
    cnt = e->cnt;
    if (cnt >= s + t->c) {
        return 1;
    }
    if (cnt >= s) {
        special_pass_receiver_pos(&v);
        rx = t->r1a;
        ry = t->r1b;
        rz = t->r1c;
        v.x -= p->x;
        v.y -= p->y;
        ang = ratan2_v4(v.x, v.y);
    } else {
        if (cnt < a) {
            fx_timer_tick(&e->cnt, side);
            return 0;
        }
        i = cnt - a;
        special_pass_receiver_pos(&v);
        v.x -= p->x;
        v.y -= p->y;
        ang = ratan2_v4(v.x, v.y);
        rx = t->r0a + (t->r1a - t->r0a) * i / t->b;
        ry = t->r0b + (t->r1b - t->r0b) * i / t->b;
        rz = t->r0c + (t->r1c - t->r0c) * i / t->b;
    }
    if (t->flag9 != 0) {
        if (special_fx_is_frozen(side) == 0) {
            e->rect = img->r[e->frame];
            e->rect.x += off[0];
            e->rect.y += off[1];
            MoveImage_v3(&e->rect, img->x + off[0], img->y + off[1]);
            e->tick++;
            if (e->tick >= img->dur[e->frame]) {
                e->tick = 0;
                e->frame++;
                if (e->frame >= img->n) {
                    e->frame = 0;
                }
            }
        }
    }
    *e->m1 = D_800FBE18;
    *e->m0 = e->mat;
    *e->m2 = e->mat;
    *e->m3 = e->mat;
    e->m0->m[0][0] = rx;
    e->m0->m[1][1] = ry;
    e->m0->m[2][2] = rz;
    e->vec->vx = 0;
    e->vec->vy = t->ty >> 12;
    e->vec->vz = t->tz >> 12;
    e->sv->vx = 0;
    e->sv->vy = 0x400;
    e->sv->vz = 0;
    matrix_set_translation(e->m2, e->vec);
    RotMatrixYXZ_gte(e->sv, e->m2);
    e->vec->vx = p->x >> 12;
    e->vec->vy = -p->z >> 12;
    e->vec->vz = p->y >> 12;
    e->sv->vx = 0;
    e->sv->vy = ang;
    e->sv->vz = 0;
    matrix_set_translation(e->m3, e->vec);
    RotMatrixYXZ_gte(e->sv, e->m3);
    matrix_compose_gte(e->m2, e->m0, e->m0);
    matrix_compose_gte(e->m3, e->m0, e->m0);
    matrix_compose_gte(e->m1, e->m0, e->m0);
    gte_set_matrix(e->m0);
    DrawSync_v2(0);
    if (t->flag7 != 0) {
        model_draw_all(buf, D_800E9628, q->u8_, 0xB);
    } else {
        model_draw_all_alt(buf, D_800E9628, q->u8_, 0xB);
    }
    fx_timer_tick(&e->cnt, side);
    return 0;
}
