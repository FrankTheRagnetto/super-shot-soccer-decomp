/* shotfx_sprite_trail_draw - Draws, each frame, a trail of small sparkle pictures that jitter, float upward and fade behind the ball or another followed point, during special-shot kind 4, and says when it is gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s32 x, y, z; } V3;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy; u8 r, g, b;
    s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { u32 length, org, offset, point, tag; } GsOT;
typedef struct { u16 start; u16 len; u16 scale; u16 idx[3]; u8 follow; u8 xD; } Ent;
typedef struct { char pad[0x1718]; s32 x; s32 y; s32 z; } G;
typedef struct {
    MATRIX *m0;             /* 0x00 */
    void *unk4[5];
    VECTOR *v;              /* 0x18 */
    void *unk1C;
    GsSPRITE *spr;          /* 0x20 */
    MATRIX *m24;            /* 0x24 */
    GsSPRITE img[3];        /* 0x28 */
    MATRIX mat;             /* 0x94 */
    V3 pos;                 /* 0xB4 */
    V3 unkC0[10];
    V3 pt[10];              /* 0x138 */
    u16 cnt;                /* 0x1B0 */
    u16 frame[10];          /* 0x1B2 */
    u8 n;                   /* 0x1C6 */
    u8 n2;
    u8 end;                 /* 0x1C8 */
} Work;
extern Ent D_800D4760[];
extern G D_800F7D28;
extern V3 D_800FC410;
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
u8 rand_byte(void);
s32 special_fx_is_frozen(u8);
void fx_timer_tick();
void matrix_set_translation();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
int fixed_mul();
int fixed_div();
int SquareRoot12_v3();
void GsSortSprite_v3(GsSPRITE *, GsOT *, u16);

s32 shotfx_sprite_trail_draw(Work *arg0, u8 arg1, u8 arg2) {
    VECTOR d;
    VECTOR q;
    VECTOR r;
    SVECTOR s;
    Ent *e;
    s32 i;
    s32 len;
    G *b;

    e = &D_800D4760[arg1];
    b = &D_800F7D28;
    if (arg0->cnt >= e->start + e->len) {
        return 1;
    }
    if (arg0->cnt < e->start) {
        if (e->follow == 0) {
            arg0->pos.x = b->x;
            arg0->pos.y = -b->z;
            arg0->pos.z = b->y;
        }
        fx_timer_tick(&arg0->cnt, arg2);
        return 0;
    }
    if (special_fx_is_frozen(arg2) == 0) {
        if (arg0->end == 0) {
            if (arg0->n < 9) {
                arg0->frame[arg0->n] = (u8)(rand_byte() >> 3) % 3;
                arg0->n2 = arg0->n = arg0->n + 1;
            }
            for (i = arg0->n - 1; i > 0; i--) {
                arg0->pt[i] = arg0->pt[i - 1];
                arg0->frame[i] = arg0->frame[i - 1];
            }
            if (e->follow != 0) {
                arg0->pt[0] = D_800FC410;
            } else {
                arg0->pt[0] = arg0->pos;
            }
            arg0->frame[0] = (u8)(rand_byte() >> 3) % 3;
            d.vx = arg0->pt[1].x - arg0->pt[0].x;
            d.vz = arg0->pt[1].z - arg0->pt[0].z;
            q.vx = fixed_mul(d.vx, d.vx);
            q.vz = fixed_mul(d.vz, d.vz);
            len = SquareRoot12_v3(q.vx + q.vz);
            if (len > 0x32000) {
                len = fixed_div(0x32000, len);
                q.vx = fixed_mul(d.vx, len);
                q.vz = fixed_mul(d.vz, len);
                r.vx = d.vx - q.vx;
                r.vz = d.vz - q.vz;
                for (i = 1; i < arg0->n; i++) {
                    arg0->pt[i].x -= r.vx;
                    arg0->pt[i].y -= 0x7000;
                    arg0->pt[i].z -= r.vz;
                }
            } else {
                for (i = 1; i < arg0->n; i++) {
                    arg0->pt[i].y -= 0xE000;
                }
            }
        } else {
            if (arg0->n == 0) {
                return 1;
            }
            arg0->n--;
        }
    }
    for (i = 1; i < arg0->n; i++) {
        if (special_fx_is_frozen(arg2) == 0) {
            arg0->pt[i].y -= 0xE000;
            arg0->v->vx = (arg0->pt[i].x >> 12) + rand_byte() % 5 - rand_byte() % 10;
            arg0->v->vy = (arg0->pt[i].y >> 12) + arg0->cnt % 10;
            arg0->v->vz = (arg0->pt[i].z >> 12) + rand_byte() % 5 - rand_byte() % 10;
        } else {
            arg0->v->vx = arg0->pt[i].x >> 12;
            arg0->v->vy = (arg0->pt[i].y >> 12) + arg0->cnt % 10;
            arg0->v->vz = arg0->pt[i].z >> 12;
        }
        *arg0->m0 = arg0->mat;
        matrix_set_translation(arg0->m0, arg0->v);
        matrix_compose_gte(&D_800FBE18, arg0->m0, arg0->m0);
        matrix_position_get(arg0->m0, arg0->m24);
        point_project_to_screen(arg0->m24, &s, D_800F0FA8);
        if ((s.vz >> 5) - 1 > 0) {
            *arg0->spr = arg0->img[arg0->frame[i]];
            arg0->spr->x = s.vx;
            arg0->spr->y = s.vy;
            arg0->spr->mx = arg0->spr->w >> 1;
            arg0->spr->my = arg0->spr->h >> 1;
            arg0->spr->r = arg0->spr->g = arg0->spr->b = 0x40 - (i << 6) / arg0->n;
            arg0->spr->rotate = 0;
            arg0->spr->scalex = arg0->spr->scaley = (e->scale << 11) / (s.vz >> 5) * (10 - i) / 10;
            GsSortSprite_v3(arg0->spr, &D_800ECE48[D_800E9628], (s.vz >> 5) - 1);
        }
    }
    if (e->follow == 0) {
        arg0->pos.x = D_800F7D28.x;
        arg0->pos.y = -D_800F7D28.z;
        arg0->pos.z = D_800F7D28.y;
    }
    fx_timer_tick(&arg0->cnt, arg2);
    return 0;
}
