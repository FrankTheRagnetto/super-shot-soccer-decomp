/* fade_update - Each frame moves the fade one step and draws the dark/light rectangle over the screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad[0xC];
    u8 r;
    u8 g;
    u8 b;
} Spr;

typedef struct {
    u8 pad[0x14];
} Ent;

extern Spr D_801165B8;
extern s32 D_801165C8;
extern u8 D_801165CC;
extern s32 D_801165D0;
extern u8 D_801165D8;
extern s32 D_801165DC;
extern s32 D_800E9628;
extern Ent D_800ECDD0[];

void func_800AB088(Spr *, Ent *, u8);

void func_80096644(void) {
    s32 v;

    if (D_801165CC != 0) {
        D_801165D0 = v = D_801165D0 + D_801165C8;
        if (D_801165CC == 1) {
            if (D_801165DC >= v) {
                D_801165D0 = D_801165DC;
                D_801165CC = 0;
            }
        } else if (v >= D_801165DC) {
            D_801165D0 = D_801165DC;
        }
        D_801165B8.r = D_801165B8.g = D_801165B8.b = D_801165D0 >> 12;
        func_800AB088(&D_801165B8, &D_800ECDD0[D_800E9628], D_801165D8);
    }
}
