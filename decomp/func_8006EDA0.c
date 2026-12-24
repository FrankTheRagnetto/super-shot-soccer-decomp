/* fx00_debris_draw - Throws small triangular bits off the flying ball, one per frame, and draws them tumbling, falling and bouncing on the grass, for special-shot kind 0, until all are gone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy, vz; } SXYZ;
typedef struct { s32 vx, vy, vz; } LXYZ;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0; u16 clut;
    s16 x1, y1;
    u8 u1, v1; u16 tpage;
    s16 x2, y2;
    u8 u2, v2; u16 pad1;
} POLY_FT3;

typedef struct {
    POLY_FT3 prim[2];
    s32 x;
    s32 y;
    s32 z;
    s16 rx, ry, rz;
    s16 pad52;
    s32 vx;
    s32 vy;
    s32 vz;
    u16 t;
    u16 age;
    u8 type;
    u8 active;
    u8 pad66[2];
} Part;

typedef struct {
    MATRIX *m0;
    MATRIX *m1;
    MATRIX *m2;
    MATRIX *m3;
    VECTOR *vec;
    s32 pad14;
    MATRIX *m6;
    MATRIX mat;
    Part parts[30];
    u16 cnt;
    u8 pad[1];
    u8 count;
} Fx;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

typedef struct { u16 a, b, c; u16 pad[4]; } FxDef;

typedef struct { u8 pad[0x18]; s32 x, y, z; } Ball;

extern FxDef D_800D5368[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Ball D_800F9428;
extern MATRIX D_800FBE18;
extern LXYZ D_800D5998[][3];
extern s32 D_800F0FA8;

void fx_debris_spawn_a();
int fx_timer_tick();
int screen_tri_visible();
int RotMatrixYXZ_gte();
int matrix_set_translation();
int matrix_compose_gte();
int matrix_position_get();
int point_project_to_screen();

s32 fx00_debris_draw(Fx *p, u8 kind, u8 speed)
{
    SVECTOR sv;
    VECTOR v;
    VECTOR v2;
    SXYZ out[3];
    SVECTOR pos;
    FxDef *def;
    u32 *ot;
    s32 bounce;
    s32 flag;
    s32 i;
    Part *part;
    s32 j;
    s32 z;
    s32 y2;
    u8 col;
    POLY_FT3 *prim;
    Ball *ball;

    def = &D_800D5368[kind];
    ot = (u32 *)D_800ECE78[D_800E9628];
    ball = &D_800F9428;
    if (p->cnt < def->a + def->b) {
        if (p->cnt < def->a) goto end;
        pos.vx = ball->x >> 12;
        pos.vy = -ball->z >> 12;
        pos.vz = ball->y >> 12;
        if (p->count + 1 < 30) {
            for (j = 0, part = p->parts; j < 30; j++, part++) {
                if (part->active == 0) {
                    fx_debris_spawn_a(part, &pos, kind);
                    p->count++;
                    break;
                }
            }
        }
    }
    *p->m1 = D_800FBE18;
    *p->m0 = p->mat;
    *p->m2 = p->mat;
    *p->m3 = p->mat;
    flag = 1;
    part = p->parts;
    for (i = 0; i < 30; i++, part++) {
        if (part->active != 0) {
            p->vec->vx = ((part->vx * part->age) >> 12) + part->x;
            p->vec->vz = ((part->vz * part->age) >> 12) + part->z;
            flag = 0;
            p->vec->vy = (part->t * part->t * 20070 + part->t * part->vy) >> 12;
            y2 = (part->t * 40140 + part->vy) >> 12;
            bounce = 0;
            if (p->vec->vy > 0) {
                bounce = y2 > 0;
            }
            sv.vx = part->rx * part->age;
            sv.vy = part->ry * part->age;
            sv.vz = part->rz * part->age;
            for (j = 0; j < 3; j++) {
                v.vx = D_800D5998[part->type][j].vx;
                v.vy = D_800D5998[part->type][j].vy;
                v.vz = D_800D5998[part->type][j].vz;
                matrix_set_translation(p->m3, &v);
                matrix_set_translation(p->m0, p->vec);
                RotMatrixYXZ_gte(&sv, p->m0);
                matrix_compose_gte(p->m0, p->m3, p->m0);
                matrix_compose_gte(p->m1, p->m0, p->m0);
                matrix_position_get(p->m0, p->m6);
                point_project_to_screen(p->m6, &out[j], D_800F0FA8);
            }
            prim = &part->prim[D_800E9628];
            prim->x0 = out[0].vx;
            prim->y0 = out[0].vy;
            prim->x1 = out[1].vx;
            prim->y1 = out[1].vy;
            prim->x2 = out[2].vx;
            prim->y2 = out[2].vy;
            prim->r0 = prim->g0 = prim->b0 = part->t * 255 / def->c;
            if (screen_tri_visible(out)) {
                z = ((out[0].vz + out[1].vz + out[2].vz) / 3 * 0x800) >> 16;
                if (z > 0) {
                    addPrim(&ot[z], &part->prim[D_800E9628]);
                }
            }
            fx_timer_tick(&part->t, speed);
            fx_timer_tick(&part->age, speed);
            if (bounce) {
                part->t = 0;
                part->t = 0;
                part->t = 0;
                part->vy = (part->vy * 8) / 10;
            }
            if (part->age > def->c) {
                part->active = 0;
                p->count--;
            }
        }
    }
    if (flag) return 1;
end:
    fx_timer_tick(&p->cnt, speed);
    return 0;
}
