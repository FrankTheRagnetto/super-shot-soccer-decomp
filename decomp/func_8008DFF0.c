/* sfx_play - Plays one numbered sound effect at the chosen effects volume (used in 100 places). */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Col4;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} Tri6;

extern Col4 D_800DDB90[];
extern s16 D_8010B2E8;
extern s16 D_8010C2FA;
extern s16 D_8010C2F6;
void func_800C5814(s32, s32, s32, s32, s32, s32, s32, s32);

void func_8008DFF0(s32 arg0) {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s16 e;

    a = D_800DDB90[arg0].a;
    b = D_800DDB90[arg0].b;
    c = D_800DDB90[arg0].c;
    d = D_800DDB90[arg0].d;
    e = D_8010B2E8;
    if (arg0 < 9) {
        func_800C5814(d, D_8010C2FA, 0, a, b, c, e, e);
    } else {
        func_800C5814(d, D_8010C2F6, 0, a, b, c, e, e);
    }
}

void func_8008E098(void) {
}

