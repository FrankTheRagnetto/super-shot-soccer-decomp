/* special19_pass_to_player - During special move kind 19, passes the ball very fast and dead straight to a team-mate, aiming ahead of him if he is running. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x6C - 0x38];
    s16 unk6C;
    u8  pad6E[0x8C - 0x6E];
    s32 unk8C;
    s32 unk90;
    u8  pad94[0x100 - 0x94];
} Obj;

extern Obj D_800F7D28[24];
extern void D_8007B4F0();

void sfx_play(int);
void special19_kick_mark(u8);
void ball_kick_reset(void);
u32 obj_dist_to_point(Obj *, s32, s32);
int fixed_div(int, int);
int fixed_mul(int, int);
int rsin(int);
int rcos_v3(int);
void obj_dist2_to_point(Obj *, s32, s32);
int angle_from_point(Obj *, s32, s32);
void ball_path_refresh(void);
void task_start(void *, int);

s16 special19_pass_to_player(u8 arg0, u8 arg1) {
    s32 x;
    s32 y;
    s16 heading;
    u32 d;
    s32 n;
    s32 sp;

    sfx_play(9);
    special19_kick_mark(arg0);
    ball_kick_reset();
    if (D_800F7D28[23].z <= 0) {
        D_800F7D28[23].z = 0x1000;
    }
    D_800F7D28[23].vz = 0;
    D_800F7D28[23].gravity = 0;
    x = D_800F7D28[arg1].x;
    y = D_800F7D28[arg1].y;
    if (D_800F7D28[arg1].speed > 0xA000) {
        heading = D_800F7D28[arg1].heading;
        sp = fixed_mul(D_800F7D28[arg1].speed, fixed_div(obj_dist_to_point(&D_800F7D28[23], x, y), 0x64000));
        x -= fixed_mul(rsin(heading), sp);
        y -= fixed_mul(rcos_v3(heading), sp);
    }
    D_800F7D28[23].unk8C = x;
    D_800F7D28[23].unk90 = y;
    obj_dist2_to_point(&D_800F7D28[23], x, y);
    sp = 0x78000;
    d = obj_dist_to_point(&D_800F7D28[23], x, y);
    n = fixed_div(d, 0x78000) >> 12;
    if (n < 0xC) {
        n = 0xC;
        sp = d / 0xC;
    }
    D_800F7D28[23].unk6C = n;
    D_800F7D28[23].speed = sp;
    heading = angle_from_point(&D_800F7D28[23], x, y) & 0xFFF;
    D_800F7D28[23].heading = heading;
    ball_path_refresh();
    task_start(D_8007B4F0, 0x27);
    return heading;
}
