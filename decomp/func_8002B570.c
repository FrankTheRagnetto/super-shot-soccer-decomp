/* sky_horizon_update - Each frame works out where the horizon is on screen for the camera angle, so the sky colour fills above it and the grass-green box fills below it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 r, g, b; } RGB;
typedef struct { s16 u0, u2, u4, y, u8_, h; } Rect6;

extern s16 D_801029BA;
extern MATRIX D_800D1404;
extern MATRIX D_800FBE18;
extern MATRIX D_800FB4C0;
extern s32 D_800F0FA8;
extern u8 D_800F77AA;
extern Rect6 D_800DB410;
extern s32 D_800FC370;
extern RGB D_800DB3FC[];
extern RGB D_800FBDE8;
int rsin(int); int rcos_v3(int); int fixed_mul(int, int);
void matrix_set_translation(MATRIX *, VECTOR *);
void matrix_compose_gte(MATRIX *, MATRIX *, MATRIX *);
void matrix_position_get(MATRIX *, MATRIX *);
void point_project_to_screen(MATRIX *, SVECTOR *, s32);

void sky_horizon_update(void)
{
    s32 t[4];
    SVECTOR sv;
    VECTOR v;
    s32 ang;
    s32 k;

    ang = D_801029BA;
    t[0] = -fixed_mul(rsin(ang), 0x37FFFF1);
    t[1] = -fixed_mul(rcos_v3(ang), 0x244443A);
    v.vx = t[0] >> 12;
    v.vy = 0;
    v.vz = t[1] >> 12;
    matrix_set_translation(&D_800D1404, &v);
    matrix_compose_gte(&D_800FBE18, &D_800D1404, (MATRIX *)0x1F800000);
    matrix_position_get((MATRIX *)0x1F800000, &D_800FB4C0);
    point_project_to_screen(&D_800FB4C0, &sv, D_800F0FA8);
    if (sv.vy >= -0x77) {
        D_800F77AA = 1;
        D_800DB410.y = sv.vy;
        D_800DB410.h = 0xF0 - sv.vy;
    } else {
        D_800F77AA = 0;
    }
    k = D_800FC370 != 0;
    D_800FBDE8.r = D_800DB3FC[k].r;
    D_800FBDE8.g = D_800DB3FC[k].g;
    D_800FBDE8.b = D_800DB3FC[k].b;
}
