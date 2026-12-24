/* ball_hit_loose - Knocks a loose ball on at first touch: in the given direction with one of five strengths, or, with no direction chosen, towards a picked team-mate or spot. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    u8 pad06[0x28 - 0x06];
    s32 gravity;
    s32 unk2C;
    s32 speed;
    u8 pad34[0xB8 - 0x34];
    s32 unkB8;
    u8 padBC[0x100 - 0xBC];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_800DCBB8[];
extern s16 D_800DCBE0[];
extern s32 D_800DCD44;
extern s32 D_800DCD48;
extern s32 D_800DCBF4;
extern void D_80079C8C(void);

extern void sfx_play(int);
extern void ball_kick_reset(void);
extern int player_pass_power_get(int);
extern void ball_set_launch_angle(int);
extern void kick_target_in_box_pick(s32 *, int, int);
extern int obj_dist2_to_point(int, s32, s32);
extern void ball_set_lift_for_target(void);
extern void ball_landing_point_set(void);
extern void ball_path_refresh(void);
extern void task_start(void *, int);

void ball_hit_loose(int arg0, u8 arg1, s16 arg2, int arg3)
{
    s32 pos[2];
    int v;
    s32 sp;
    s32 x;

    sfx_play(0xC);
    ball_kick_reset();
    D_800F7D28[23].heading = arg2;
    if (arg3 >= 5) {
        arg3 = 4;
    }
    if (!(arg2 & 0x8000)) {
        v = player_pass_power_get(arg1);
        sp = D_800DCBB8[arg3 + 5] * v;
        x = D_800DCBE0[arg3 + 5] * v;
        D_800F7D28[23].gravity = D_800DCD44;
        sp += D_800DCBB8[arg3];
        x += D_800DCBE0[arg3];
        D_800F7D28[23].speed = sp;
        ball_set_launch_angle((s16)x);
    } else {
        kick_target_in_box_pick(pos, arg0, arg1);
        D_800F7D28[23].unkB8 = obj_dist2_to_point(arg0, pos[0], pos[1]);
        D_800F7D28[23].gravity = D_800DCD48;
        D_800F7D28[23].speed = D_800DCBF4;
        ball_set_lift_for_target();
        ball_landing_point_set();
    }
    ball_path_refresh();
    task_start(D_80079C8C, 0x27);
}
