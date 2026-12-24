/* pass_lead_point - Works out the spot just ahead of a running team-mate where a pass should meet him, kept inside the pitch. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj {
    u8 pad00[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;

typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;

extern Obj D_800F7D28[24];

extern int func_8004B5D0(Obj *, s32, s32);
extern int func_8004B634(Obj *, s32, s32);
extern int func_8007D02C(int);
extern int func_8007D194(int, int, int, int);
extern int func_8007D260(int, int, int);
extern int func_80075D48(int, int);
extern int rsin(int);
extern int rcos_v3(int);

Vec2 func_8007D2D8(u8 idx, int arg2, int arg3)
{
    Vec2 r;
    s32 x;
    s32 y;
    int a;
    int d;
    int ang;

    x = D_800F7D28[idx].x;
    y = D_800F7D28[idx].y;
    a = func_8004B5D0(&D_800F7D28[23], x, y);
    d = func_8004B634(&D_800F7D28[23], x, y);
    ang = func_8007D02C(idx);
    if (arg2 < 0x10000) {
        d = 0x1000;
    } else {
        d = func_8007D260(func_8007D194(d, a, ang, arg3), arg2, arg3);
    }
    r.x = x - func_80075D48(rsin(ang), d);
    r.y = y - func_80075D48(rcos_v3(ang), d);
    if (r.x > 0x1B77778) {
        r.x = 0x1B77778;
    } else if (r.x < -0x1B77778) {
        r.x = -0x1B77778;
    }
    return r;
}
