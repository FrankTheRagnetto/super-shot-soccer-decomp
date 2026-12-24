/* fx27_beams_init - Prepares the eight beams that will spread from a point above the player down to the ground during the 'Tower' special move (kind 27), each with a random direction and turning speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;
extern Obj D_800F7D28[24];
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { u32 tag; u8 r0, g0, b0, code; u8 rest[0x20]; } Poly;
typedef struct { u8 pad[8]; s32 x8; u8 pad0C[0x16 - 0x0C]; u8 r, g, b; u8 pad19[0x1C - 0x19]; } Ent;
typedef struct {
    u8 pad00[0x18];
    MATRIX m;
    Poly p[2][8][5];
    u16 xCB8[8];
    s16 xCC8[8];
    s16 xCD8;
    s16 xCDA;
    s16 xCDC;
    s16 xCDE;
    u8 padCE0[0xD40 - 0xCE0];
    u16 xD40;
    u8 padD42[0xD52 - 0xD42];
    u8 xD52;
} W;
extern Ent D_800D5008[];
void func_800AACD8();
void func_800AAC88();
void func_800A0F88();
u32 func_80075088();

void func_80068098(W *w, u16 arg1, u8 arg2) {
    Ent *e;
    Obj *o;
    s16 *b;
    u16 *a;
    MATRIX *m;
    s32 i;
    s32 j;
    s32 k;

    e = &D_800D5008[arg2];
    i = 0;
    m = &w->m;
    a = w->xCB8;
    b = w->xCC8;
    o = &D_800F7D28[w->xD52];
    w->xD40 = arg1;
    for (; i < 2; i++) {
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 5; k++) {
                    func_800AACD8(&w->p[i][j][k]);
                    func_800AAC88(&w->p[i][j][k], 1);
                    w->p[i][j][k].r0 = e->r;
                    w->p[i][j][k].g0 = e->g;
                    w->p[i][j][k].b0 = e->b;
                }
            }
    }
    if (w) k = 0;
    w->xCDA = o->x >> 12;
    w->xCDC = -e->x8 >> 12;
    w->xCDE = o->y >> 12;
    func_800A0F88(m, 0, 0x20);
    for (i = 0; i < 3; i++) {
        m->m[i][i] = 0x1000;
    }
    for (i = 0; i < 8; i++) {
        a[i] = func_80075088() & 0xFFF;
        b[i] = func_80075088() % 300 - 150;
    }

}
