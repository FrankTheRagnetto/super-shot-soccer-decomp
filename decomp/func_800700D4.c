/* fx33_debris_draw - Throws 20 small triangular bits all at once from the ball, the player or the special target point, and draws them tumbling, falling and bouncing until all are gone. */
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
    VECTOR *off;
    SVECTOR *sv;
    MATRIX *m7;
    MATRIX mat;
    Part parts[20];
    u16 cnt;
    u8 who;
    u8 count;
} Fx;

typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

typedef struct { u16 a, b, c, pad6; s16 x, y, z; u16 padE[3]; u8 type; u8 pad15; } FxDef;

typedef struct { u8 pad[0x18]; s32 x, y, z; u8 pad24[0x100 - 0x24]; } Obj;

extern FxDef D_800D53D0[];
extern s32 D_800E9628;
extern u8 D_800ECE78[][0x2000];
extern Obj D_800F7D28[24];
extern s32 D_800FC388[];
extern MATRIX D_800FBE18;
extern LXYZ D_800D5A04[][3];
extern s32 D_800F0FA8;

void fx_debris_spawn_b();
int fx_timer_tick();
int screen_tri_visible();
int RotMatrixYXZ_gte();
int matrix_set_translation();
void matrix_compose_gte();
int matrix_position_get();
int point_project_to_screen();

s32 fx33_debris_draw(Fx *p, u8 kind, u8 speed)
{
    SVECTOR sv;
    VECTOR v;
    VECTOR v2;
    SXYZ out[3];
    SVECTOR pos;
    FxDef *def;
    u32 *ot;
    s32 y2;
    s32 bounce;
    s32 flag;
    s32 i;
    Part *part;
    s32 j;
    s32 z;
    s32 vx, vz;
    POLY_FT3 *prim;

    def = &D_800D53D0[kind];
    ot = (u32 *)D_800ECE78[D_800E9628];
    if (p->cnt < def->a + def->b && p->cnt <= def->a) {
        if (p->cnt != def->a) goto end;
        switch (def->type) {
        case 1:
            pos.vx = def->x + (D_800F7D28[p->who].x >> 12);
            pos.vy = def->y + (-D_800F7D28[p->who].z >> 12);
            pos.vz = def->z + (D_800F7D28[p->who].y >> 12);
            break;
        case 2:
            pos.vx = def->x + (D_800FC388[0] >> 12);
            pos.vy = def->y + (-D_800FC388[2] >> 12);
            pos.vz = def->z + (D_800FC388[1] >> 12);
            break;
        default:
            pos.vx = def->x + (D_800F7D28[23].x >> 12);
            pos.vy = def->y + (-D_800F7D28[23].z >> 12);
            pos.vz = def->z + (D_800F7D28[23].y >> 12);
            break;
        }
        for (j = 0, part = p->parts; j < 20; j++, part++) {
            fx_debris_spawn_b(part, &pos, kind);
            p->count++;
        }
    }
    *p->m1 = D_800FBE18;
    *p->m0 = p->mat;
    *p->m2 = p->mat;
    *p->m3 = p->mat;
    flag = 1;
    part = p->parts;
    for (i = 0; i < 20; i++, part++) {
        if (part->active != 0) {
            flag = 0;
            bounce = 0;
            vx = part->vx;
            vz = part->vz;
            p->vec->vx = p->vec->vz = 0;
            for (j = 0; j < part->age; j++) {
                p->vec->vx += vx;
                p->vec->vz += vz;
            }
            p->vec->vx >>= 12;
            p->vec->vz >>= 12;
            p->vec->vx += part->x;
            p->vec->vz += part->z;
            p->vec->vy = ((part->t * part->t * 20070 + part->t * part->vy) >> 12) + part->y;
            y2 = (part->t * 40140 + part->vy) >> 12;
            if (p->vec->vy > 0 && y2 > 0) {
                bounce = 1;
            }
            p->sv->vx = part->rx * part->age;
            p->sv->vy = part->ry * part->age;
            p->sv->vz = part->rz * part->age;
            matrix_set_translation(p->m0, p->vec);
            RotMatrixYXZ_gte(p->sv, p->m0);
            matrix_compose_gte(p->m1, p->m0, p->m0);
            for (j = 0; j < 3; j++) {
                *p->m3 = p->mat;
                p->off->vx = D_800D5A04[part->type][j].vx;
                p->off->vy = D_800D5A04[part->type][j].vy;
                p->off->vz = D_800D5A04[part->type][j].vz;
                matrix_set_translation(p->m3, p->off);
                matrix_compose_gte(p->m0, p->m3, p->m2);
                matrix_position_get(p->m2, p->m7);
                point_project_to_screen(p->m7, &out[j], D_800F0FA8);
            }
            if (screen_tri_visible(out)) {
                prim = &part->prim[D_800E9628];
                prim->x0 = out[0].vx;
                prim->y0 = out[0].vy;
                prim->x1 = out[1].vx;
                prim->y1 = out[1].vy;
                prim->x2 = out[2].vx;
                prim->y2 = out[2].vy;
                prim->r0 = prim->g0 = prim->b0 = part->t * 255 / def->c;
                z = (s16)((out[0].vz + out[1].vz + out[2].vz) / 3) >> 5;
                if (out[0].vz > 0 && out[1].vz > 0 && out[2].vz > 0) {
                    addPrim(&ot[z], &part->prim[D_800E9628]);
                }
            }
            fx_timer_tick(&part->t, speed);
            fx_timer_tick(&part->age, speed);
            if (bounce) {
                part->t = 0;
                part->t = 0;
                part->t = 0;
                part->t = 0;
                part->t = 0;
                part->y = 0;
                part->vy = -(((y2 * 8) / 10) << 12);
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
