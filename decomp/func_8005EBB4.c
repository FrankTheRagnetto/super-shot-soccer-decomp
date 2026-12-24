/* shotfx_ball_light_rays_init - Prepares the burst of 14 light rays that shoot out from the ball on screen during the special shots of kinds 0, 1, 7 and 29: builds their triangle pieces and gives each ray its angle and start time. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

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
    u16 w;
    u16 h;
    u16 clut_x;
    u16 clut_y;
    u16 mx;
    u16 my;
    u8  u;
    u8  v;
    u8  pad12[2];
} SpriteFrame;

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
} POLY_FT3;

typedef struct {
    u8 pad[4];
    u16 frame;
    u8 pad6[4];
} SprDef;

typedef struct {
    POLY_FT3 poly[2][14];
    s16 unk380[14];
    s16 unk39C[14];
    s16 unk3B8[14];
    u8 unk3D4[14];
    u8 unk3E2[14];
    s16 unk3F0;
} Work;

extern SprDef D_800D466C[];
extern SprDef D_800D46D0[];
extern SpriteFrame D_800D5CC8[];

void func_80059E9C();
void func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_8005EBB4(Work *arg0, s16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    SprDef *d;

    arg0->unk3F0 = arg1;
    d = (SprDef *)(arg2 * 10 + (u8 *)D_800D466C);
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 14; j++) {
            ((P_TAG *)&arg0->poly[i][j])->len = (u8)7, ((P_TAG *)&arg0->poly[i][j])->code = (u8)0x24;
            func_800AAC88(&arg0->poly[i][j], 1);
            arg0->poly[i][j].u0 = spr.u;
            arg0->poly[i][j].u1 = spr.u + spr.w - 1;
            arg0->poly[i][j].u2 = spr.u + spr.w / 2;
            arg0->poly[i][j].v1 = arg0->poly[i][j].v0 = spr.v;
            arg0->poly[i][j].v2 = spr.v + spr.h - 1;
            if (arg3 == 1) {
                arg0->poly[i][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                arg0->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            } else {
                arg0->poly[i][j].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                arg0->poly[i][j].clut = func_800AAC08(spr.cx, spr.cy);
            }
        }
    }
    for (j = 0; j < 14; j++) {
        arg0->unk3B8[j] = 0;
        arg0->unk3D4[j] = 0;
        arg0->unk3E2[j] = 0;
        arg0->unk380[j] = D_800D46D0[j].frame;
        arg0->unk39C[j] = 0x4CC;
    }
}
