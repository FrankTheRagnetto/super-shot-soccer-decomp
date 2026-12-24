/* bounce_shot_burst_init - Prepares the three bursts of the bouncing special shot (kind 6, teams 1, 2, 5) that appear where the heavy ball hits the ground: places them at the ball and builds their picture pieces in the team's colours. */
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
    u8 pad[0x26];
    u16 frame;
} SprDef;

typedef struct {
    POLY_FT4 poly[2][8];
    u8 pad280[0x28C - 0x280];
    u8 flag;
    u8 pad28D[3];
} Elem;

typedef struct {
    u8 pad[0x30];
    Elem e[3];
    s16 vx, vy, vz;
    u16 unk7E6;
} Work;

typedef struct {
    u8 pad[0x18];
    s32 vx, vy, vz;
} Cam;

extern SprDef D_800D4410[];
extern SpriteFrame D_800D5CC8[];
extern Cam D_800F9428;
extern u8 D_800FC3FC;
extern u8 D_800FC41C[];

void func_80059E9C();
void func_800AACD8();
void func_800AAC88();
u16 func_800AABC8();
u16 func_800AAC08();

void func_8005C488(Work *arg0, u16 arg1, u8 arg2, u8 arg3) {
    GsSPRITE spr;
    s32 i;
    s32 j;
    s32 k;
    SprDef *d;
    Cam *c;

    d = (SprDef *)(arg2 * 40 + (u8 *)D_800D4410);
    c = &D_800F9428;
    func_80059E9C(&spr, &D_800D5CC8[d->frame], arg3);
    D_800FC3FC = 1;
    for (i = 0; i < 3; i++) {
        arg0->vx = c->vx >> 12;
        arg0->vy = -c->vz >> 12;
        arg0->vz = c->vy >> 12;
    }
    arg0->unk7E6 = arg1;
    for (i = 0; i < 3; i++) {
        D_800FC41C[i] = 0;
        arg0->e[i].flag = 0;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 8; k++) {
                func_800AACD8(&arg0->e[i].poly[j][k]);
                func_800AAC88(&arg0->e[i].poly[j][k], 1);
                arg0->e[i].poly[j][k].r0 = arg0->e[i].poly[j][k].g0 = arg0->e[i].poly[j][k].b0 = 0x80;
                arg0->e[i].poly[j][k].u0 = arg0->e[i].poly[j][k].u1 = spr.u;
                arg0->e[i].poly[j][k].u2 = arg0->e[i].poly[j][k].u3 = spr.u + spr.w - 1;
                arg0->e[i].poly[j][k].v0 = arg0->e[i].poly[j][k].v2 = spr.v;
                arg0->e[i].poly[j][k].v1 = arg0->e[i].poly[j][k].v3 = spr.v + spr.h - 1;
                if (arg3 == 1) {
                    arg0->e[i].poly[j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x300, 0x100);
                    arg0->e[i].poly[j][k].clut = func_800AAC08(spr.cx, spr.cy);
                } else {
                    arg0->e[i].poly[j][k].tpage = func_800AABC8((spr.attribute >> 24) & 3, 1, 0x340, 0x100);
                    arg0->e[i].poly[j][k].clut = func_800AAC08(spr.cx, spr.cy);
                }
            }
        }
    }
}
