/* fx27_column_draw - Draws, each frame, a flickering upright column of light rising from the player's spot, for special-move kind 27, and says when it is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u32 addr : 24; u32 len : 8; u8 r0, g0, b0, code; } P_TAG;
typedef struct {
    u32 addr : 24; u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} POLY_FT4;
typedef struct {
    u32 attribute; s16 x, y; u16 w, h; u16 tpage; u8 u, v; s16 cx, cy; u8 r, g, b;
    s16 mx, my; s16 scalex, scaley; s32 rotate;
} GsSPRITE;
typedef struct { u32 attribute; u16 d[8]; } SpriteFrame;
typedef struct { u16 start; u16 len; s32 unk4; s32 h; s32 y; u16 frame[6]; } Ent;
typedef struct {
    MATRIX *m0;             /* 0x00 */
    MATRIX *m4;
    void *unk8;
    VECTOR *v;              /* 0x0C */
    void *unk10;
    MATRIX *m14;            /* 0x14 */
    MATRIX mat;             /* 0x18 */
    POLY_FT4 poly[2][5];    /* 0x38 */
    s16 pos[3];             /* 0x1C8 */
    s16 a[3];               /* 0x1CE */
    s16 b[3];               /* 0x1D4 */
    u16 cnt;                /* 0x1DA */
    u16 frame;              /* 0x1DC */
    u8 who;
} Work;
extern Ent D_800D505C[];
extern SpriteFrame D_800D5CC8[];
extern MATRIX D_800FBE18;
extern s32 D_800F0FA8;
extern s32 D_800E9628;
extern u32 D_800ECE78[][0x800];
void func_80075EBC();
void func_80075F1C();
void func_80075DB8();
void func_80075E38();
void func_8005982C();
void func_80059E9C();
void func_80059B54(s16 *, s16 *, u16);
s32 func_800598AC(u8);
s32 func_8005A374();
u32 func_80074FF8();
u16 func_800AABC8();
u16 func_800AAC08();
#define addPrim(ot, p) \
    ((P_TAG *)(p))->addr = ((P_TAG *)(ot))->addr, ((P_TAG *)(ot))->addr = (u32)(p)

s32 func_80068F68(Work *arg0, u8 arg1, u8 arg2) {
    GsSPRITE spr;
    s16 c[4][4];
    s16 pts[6][3];
    s16 out[6][3];
    s16 chk[4][3];
    Ent *e;
    u32 *ot;
    s32 i, j;
    s32 r;
    s32 z;

    e = &D_800D505C[arg1];
    ot = D_800ECE78[D_800E9628];
    if (arg0->cnt >= e->start + e->len) {
        return 1;
    }
    if (arg0->cnt < e->start) {
        func_8005982C(&arg0->cnt, arg2);
        return 0;
    }
    if (func_800598AC(arg2) == 0) {
        r = (u8)(func_80074FF8() % 3);
        if (r != arg0->frame) {
            arg0->frame = r;
        } else {
            arg0->frame = (r + 1) % 3;
        }
        arg0->a[0] = arg0->pos[0];
        arg0->a[1] = arg0->pos[1];
        arg0->a[2] = arg0->pos[2];
        arg0->b[0] = arg0->pos[0];
        arg0->b[1] = arg0->pos[1] - (e->h >> 12);
        arg0->b[2] = arg0->pos[2];
    }
    for (i = 0; i < 5; i++) {
        func_80059E9C(&spr, &D_800D5CC8[e->frame[arg0->frame]], arg2);
        arg0->poly[D_800E9628][i].u0 = arg0->poly[D_800E9628][i].u2 = spr.u;
        arg0->poly[D_800E9628][i].u1 = arg0->poly[D_800E9628][i].u3 = spr.u + spr.w - 1;
        arg0->poly[D_800E9628][i].v0 = arg0->poly[D_800E9628][i].v1 = spr.v + spr.h * i / 5;
        arg0->poly[D_800E9628][i].v2 = arg0->poly[D_800E9628][i].v3 = spr.v + (u8)(spr.h * (i + 1) / 5 - 1);
        if (arg2 == 1) {
            arg0->poly[D_800E9628][i].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
            arg0->poly[D_800E9628][i].clut = func_800AAC08(spr.cx, spr.cy);
        } else {
            arg0->poly[D_800E9628][i].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
            arg0->poly[D_800E9628][i].clut = func_800AAC08(spr.cx, spr.cy);
        }
    }
    pts[0][0] = arg0->a[0];
    pts[0][1] = arg0->a[1];
    pts[0][2] = arg0->a[2];
    for (i = 1; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            pts[i][j] = arg0->a[j] + (arg0->b[j] - arg0->a[j]) * i / 5;
        }
    }
    pts[5][0] = arg0->b[0];
    pts[5][1] = arg0->b[1];
    pts[5][2] = arg0->b[2];
    *arg0->m4 = D_800FBE18;
    for (i = 0; i < 6; i++) {
        *arg0->m0 = arg0->mat;
        arg0->v->vx = pts[i][0];
        arg0->v->vy = pts[i][1];
        arg0->v->vz = pts[i][2];
        func_80075EBC(arg0->m0, arg0->v);
        func_80075F1C(arg0->m4, arg0->m0, arg0->m0);
        func_80075DB8(arg0->m0, arg0->m14);
        func_80075E38(arg0->m14, out[i], D_800F0FA8);
    }
    for (i = 0; i < 5; i++) {
        if ((out[i][2] >> 4) > 0) {
            func_80059B54(c[0], out[i], 0x1388 / (out[i][2] >> 4));
            arg0->poly[D_800E9628][i].x0 = c[0][0];
            arg0->poly[D_800E9628][i].y0 = c[0][1];
            arg0->poly[D_800E9628][i].x1 = c[3][0];
            arg0->poly[D_800E9628][i].y1 = c[3][1];
            if ((out[i + 1][2] >> 4) > 0) {
                func_80059B54(c[0], out[i], 0x1388 / (out[i + 1][2] >> 4));
                arg0->poly[D_800E9628][i].x2 = c[1][0];
                arg0->poly[D_800E9628][i].y2 = c[1][1];
                arg0->poly[D_800E9628][i].x3 = c[2][0];
                arg0->poly[D_800E9628][i].y3 = c[2][1];
                chk[0][0] = arg0->poly[D_800E9628][i].x0;
                chk[0][1] = arg0->poly[D_800E9628][i].y0;
                chk[1][0] = arg0->poly[D_800E9628][i].x1;
                chk[1][1] = arg0->poly[D_800E9628][i].y1;
                chk[2][0] = arg0->poly[D_800E9628][i].x2;
                chk[2][1] = arg0->poly[D_800E9628][i].y2;
                chk[3][0] = arg0->poly[D_800E9628][i].x3;
                chk[3][1] = arg0->poly[D_800E9628][i].y3;
                if (func_8005A374(chk) != 0) {
                    z = (out[i][2] + out[i + 1][2]) >> 6;
                    if (z >= 0) {
                        addPrim(&ot[z], &arg0->poly[D_800E9628][i]);
                    }
                }
            }
        }
    }
    func_8005982C(&arg0->cnt, arg2);
    return 0;
}
