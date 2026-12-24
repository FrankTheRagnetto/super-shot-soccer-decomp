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

extern int angle_from_point(Obj *, s32, s32);
extern int obj_dist_to_point(Obj *, s32, s32);
extern int receiver_run_heading(int);
extern int pass_lead_scale_by_dist_angle(int, int, int, int);
extern int lead_distance_by_speed(int, int, int);
extern int fixed_mul(int, int);
extern int rsin(int);
extern int rcos_v3(int);

Vec2 pass_lead_point(u8 idx, int arg2, int arg3)
{
    Vec2 r;
    s32 x;
    s32 y;
    int a;
    int d;
    int ang;

    x = D_800F7D28[idx].x;
    y = D_800F7D28[idx].y;
    a = angle_from_point(&D_800F7D28[23], x, y);
    d = obj_dist_to_point(&D_800F7D28[23], x, y);
    ang = receiver_run_heading(idx);
    if (arg2 < 0x10000) {
        d = 0x1000;
    } else {
        d = lead_distance_by_speed(pass_lead_scale_by_dist_angle(d, a, ang, arg3), arg2, arg3);
    }
    r.x = x - fixed_mul(rsin(ang), d);
    r.y = y - fixed_mul(rcos_v3(ang), d);
    if (r.x > 0x1B77778) {
        r.x = 0x1B77778;
    } else if (r.x < -0x1B77778) {
        r.x = -0x1B77778;
    }
    return r;
}
