/* shotfx_gather_sprites_init - Prepares 16 small pictures that will rush in towards the ball from all round it during a special-shot effect, each with a random direction and its own start point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x84];
    s32 x84[16];
    s32 xC4[16];
    s16 x104[16];
    u16 x124;
    u8 x126[16];
    u8 x136[16];
    u8 pad146[0x10];
    u8 x156[16];
} Obj;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u16 xC;
    u8 padE[0x20 - 0xE];
} Tbl;

extern Tbl D_800D3F9C[];
extern u8 D_800D419C[];

int func_80075088();

void func_8005A508(Obj *arg0, u16 arg1, u8 arg2) {
    Tbl *t = &D_800D3F9C[arg2];
    s32 i = 0;
    u8 *p, *pb;
    u32 v;
    s32 *q, *qb;
    s32 r, w, a;

loop:
        arg0->x136[i] = 1;
        pb = arg0->x126;
        p = pb + i;
        *p = D_800D419C[i];
        arg0->x156[i] = 0;
        arg0->x104[i] = func_80075088();
        arg0->xC4[i] = t->x4;
        v = *p;
        qb = arg0->x84;
        q = qb + i;
        w = (s32)(t->x8 * v * v) >> 1;
        a = t->x4;
        a *= v;
        r = (t->xC << 12) - (w + a);
        *q = r;
        if (r <= 0) {
            *q = t->xC << 12;
        }
        i++;
        if (i < 16) goto loop;
    arg0->x124 = arg1;
}
