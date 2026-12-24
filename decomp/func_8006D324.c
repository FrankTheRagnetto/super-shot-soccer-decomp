/* fx28_falling_bits_draw - Shows, each frame, up to 30 small pictures that appear at random around the player, sink slowly while rocking from side to side and fade away, for special-move kind 28. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct {
    u32 length; u32 org; u32 offset; u32 point; u32 tag;
} GsOT;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy;
    u8 r, g, b; u8 pad; s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { s32 vx, vy, vz; } Pos;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 x, y, z; } Scr;
typedef struct {
    s16 x, y, z;
    s16 pad6;
    s32 a;
    s32 b;
    s32 c;
    u16 timer;
    u8 alpha;
    u8 alive;
    s8 fade;
    u8 pad19[3];
} Part;
typedef struct {
    GsSPRITE *spr;
    MATRIX *m;
    MATRIX *m2;
    Pos *v;
    u8 pad10[0x30 - 0x10];
    Part p[30];
    u16 timer;
    u8 count;
    u8 done;
    u8 obj;
} W;
typedef struct { u16 start; u16 len; s32 acc; u16 frame; u16 padA; } E;
typedef struct {
    u8 pad0[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;

extern s32 D_800F0FA8;
extern MATRIX D_800FBE18;
extern E D_800D52B8[];
extern u8 D_800D5FFC[];
extern Obj D_800F7D28[];
extern u8 D_800D5CC8[][0x14];
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void fx_timer_tick(u16 *, u8);
s32 special_fx_is_frozen(u8);
void fx_sprite_from_def();
u8 rand_byte(void);
void fx28_falling_bit_spawn();
void memset();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 fx28_falling_bits_draw(W *w, u8 id, u8 arg2)
{
    GsSPRITE spr;
    GsSPRITE spr2;
    VECTOR v;
    MATRIX mat;
    Scr p;
    VECTOR out;
    Scr s;
    E *e;
    Obj *o;
    Part *q;
    s32 i;
    s32 j;
    s32 n;

    e = &D_800D52B8[id];
    o = &D_800F7D28[w->obj];
    fx_sprite_from_def(&spr, D_800D5FFC, arg2);
    if (w->timer < e->start + e->len) {
        if (w->timer < e->start) {
            fx_timer_tick(&w->timer, arg2);
            return 0;
        }
        p.y = -150;
        p.x = o->x >> 12;
        p.z = o->y >> 12;
        if (special_fx_is_frozen(arg2) == 0) {
            n = rand_byte() & 1;
            if (w->timer == e->start && n == 0) {
                n = 1;
            }
            for (i = 0; i < n; i++) {
                if (w->count + 1 < 30) {
                    for (j = 0; j < 30; j++) {
                        if (w->p[j].alive == 0) {
                            fx28_falling_bit_spawn(&w->p[j], &p, id);
                            w->count++;
                            break;
                        }
                    }
                } else {
                    break;
                }
            }
        }
    }
    *w->m2 = D_800FBE18;
    w->done = 0;
    if (special_fx_is_frozen(arg2) == 0) {
        w->done = 1;
    }
    for (i = 0, q = w->p; i < 30; i++, q++) {
        if (q->alive) {
            w->done = 0;
            w->v->vx = q->x;
            w->v->vy = q->y + q->timer * 3;
            if (w->v->vy > 0) {
                w->v->vy = 0;
            }
            w->v->vz = q->z;
            memset(w->m, 0, 0x20);
            matrix_set_translation(w->m, w->v);
            matrix_compose_gte(w->m2, w->m, w->m);
            matrix_position_get(w->m, &out);
            point_project_to_screen(&out, &s, D_800F0FA8);
            if ((s.z >> 5) > 0) {
                fx_sprite_from_def(w->spr, D_800D5CC8[e->frame], arg2);
                w->spr->x = s.x;
                w->spr->y = s.y;
                w->spr->scalex = w->spr->scaley = 0x32000 / (s.z >> 5);
                w->spr->rotate = q->a;
                w->spr->r = w->spr->g = w->spr->b = q->alpha;
                GsSortSprite_v3(w->spr, &D_800ECE48[D_800E9628], s.z >> 5);
            }
            if (special_fx_is_frozen(arg2) == 0) {
                q->a += q->b;
                if (q->a < 0) {
                    q->c = e->acc;
                } else {
                    q->c = -e->acc;
                }
                q->b += q->c;
                if (q->alpha > q->fade) {
                    q->alpha -= q->fade;
                } else {
                    q->alive = 0;
                    w->count--;
                }
            }
            fx_timer_tick(&q->timer, arg2);
        }
    }
    if (w->done) {
        return 1;
    }
    fx_timer_tick(&w->timer, arg2);
    return 0;
}
