/* fx27_lightning_draw - Draws, each frame, three jagged lines like lightning that jump about at random from one point down to the ground around it, during the 'Tower' special move (kind 27), and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 attribute; s16 x0, y0, x1, y1; u8 r, g, b; } GsLINE;
typedef struct { u32 length, org, offset, point, tag; } GsOT;
typedef struct { u8 pad0[0xA]; s16 unk0A; u8 padC[0x100 - 0xC]; } Obj;
typedef struct { u16 start; u16 len; s32 h; s32 y; s32 rad; u8 r, g, b; } Ent;
typedef struct {
    GsLINE *line;       /* 0x00 */
    MATRIX *m4;
    MATRIX *m8;
    MATRIX *mC;
    VECTOR *v;          /* 0x10 */
    SVECTOR *r;         /* 0x14 */
    MATRIX *m18;        /* 0x18 */
    MATRIX mat;         /* 0x1C */
    s16 rot[3];         /* 0x3C */
    s16 ang;            /* 0x42 */
    s16 x, y, z;        /* 0x44 */
    s16 pt[3][7][3];    /* 0x4A */
    u16 cnt;            /* 0xC8 */
    u8 unkCA;
    u8 who;             /* 0xCB */
} Work;
extern Ent D_800D4FCC[];
extern Obj D_800F7D28[];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern GsOT D_800ECE48[];
void matrix_set_translation();
void RotMatrixYXZ_gte();
void matrix_compose_gte();
void matrix_position_get();
void point_project_to_screen();
void fx_timer_tick();
void GsSortLine(GsLINE *, GsOT *, u16);
s32 special_fx_is_frozen(u8);
s32 screen_line_visible();
u32 rand16();
int rcos_v3();
int rsin();
int fixed_mul();

s32 fx27_lightning_draw(Work *arg0, u8 arg1, u8 arg2) {
    VECTOR v;
    s16 out[7][3];
    Ent *e;
    Obj *o;
    s32 j, i, k;
    s16 n;
    s32 z;

    e = &D_800D4FCC[arg1];
    o = &D_800F7D28[arg0->who];
    if (arg0->cnt >= e->start + e->len) {
        return 1;
    }
    if (arg0->cnt <= e->start) {
        if (arg0->cnt != e->start) {
            fx_timer_tick(&arg0->cnt, arg2);
            return 0;
        }
        arg0->ang = o->unk0A;
    }
    *arg0->m8 = D_800FBE18;
    *arg0->mC = arg0->mat;
    v.vx = 0;
    v.vy = 0;
    v.vz = e->h >> 12;
    matrix_set_translation(arg0->mC, &v);
    for (i = 0; i < 3; i++) {
        if (special_fx_is_frozen(arg2) == 0) {
            arg0->rot[i] = arg0->rot[i] + rand16() % 1000 - 500;
            arg0->pt[i][0][0] = arg0->x;
            arg0->pt[i][0][1] = arg0->y;
            arg0->pt[i][0][2] = arg0->z;
            arg0->pt[i][6][0] = arg0->x + (fixed_mul(e->rad, rcos_v3(arg0->rot[i])) >> 12);
            arg0->pt[i][6][1] = 0;
            arg0->pt[i][6][2] = arg0->z - (fixed_mul(e->rad, rsin(arg0->rot[i])) >> 12);
            for (j = 1; j < 6; j++) {
                for (k = 0; k < 3; k++) {
                    n = rand16() % 600;
                    n -= 300;
                    arg0->pt[i][j][k] = arg0->pt[i][0][k] + (arg0->pt[i][6][k] - arg0->pt[i][0][k]) * j / 6;
                    arg0->pt[i][j][k] += n;
                }
            }
        }
        for (j = 0; j < 7; j++) {
            *arg0->m4 = arg0->mat;
            arg0->v->vx = arg0->pt[i][j][0];
            arg0->v->vy = arg0->pt[i][j][1];
            arg0->v->vz = arg0->pt[i][j][2];
            matrix_set_translation(arg0->m4, arg0->v);
            arg0->r->vx = 0;
            arg0->r->vy = arg0->ang;
            arg0->r->vz = 0;
            RotMatrixYXZ_gte(arg0->r, arg0->m4);
            matrix_compose_gte(arg0->m4, arg0->mC, arg0->m4);
            matrix_compose_gte(arg0->m8, arg0->m4, arg0->m4);
            matrix_position_get(arg0->m4, arg0->m18);
            point_project_to_screen(arg0->m18, out[j], D_800F0FA8);
        }
        for (j = 0; j < 6; j++) {
            if (screen_line_visible(out[j]) != 0) {
                arg0->line->attribute = 0;
                arg0->line->x0 = out[j][0];
                arg0->line->y0 = out[j][1];
                arg0->line->x1 = out[j + 1][0];
                arg0->line->y1 = out[j + 1][1];
                arg0->line->r = e->r;
                arg0->line->g = e->g;
                arg0->line->b = e->b;
                z = (out[j][2] + out[j + 1][2]) >> 6;
                if (z >= 0) {
                    GsSortLine(arg0->line, &D_800ECE48[D_800E9628], z);
                }
            }
        }
    }
    fx_timer_tick(&arg0->cnt, arg2);
    return 0;
}
