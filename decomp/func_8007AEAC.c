/* ball_strike_loose_at_goal - Sends a loose ball at goal from a first-time strike, with speed and height depending on the kind of strike (ten kinds), the distance to goal and the player's volley power. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[4];
    s16 heading;
    s16 spin;
    u8  pad08[0x28 - 0x08];
    s32 gravity;
    s32 unk2C;
    s32 speed;
    u8  pad34[0x100 - 0x34];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_80079C8C;
extern s32 D_800DC558[];
extern s16 D_800DC598[];
extern s32 D_800DCD60;
extern s32 D_800DC5B8[];
extern s16 D_800DC5F8[];
extern s32 D_800DCD64;
extern s32 D_800DC618[];
extern s16 D_800DC658[];
extern s32 D_800DCD68;
extern s32 D_800DC678[];
extern s16 D_800DC6B8[];
extern s32 D_800DCD6C;
extern s32 D_800DC6D8[];
extern s16 D_800DC718[];
extern s32 D_800DCD70;
extern s32 D_800DC738[];
extern s16 D_800DC778[];
extern s32 D_800DCD74;
extern s32 D_800DC798[];
extern s16 D_800DC7D8[];
extern s32 D_800DCD78;
extern s32 D_800DC7F8[];
extern s16 D_800DC838[];
extern s32 D_800DCD7C;
extern s32 D_800DC858[];
extern s16 D_800DC898[];
extern s32 D_800DCD80;
extern s32 D_800DC8B8[];
extern s16 D_800DC8F8[];
extern s32 D_800DCD84;

void task_start(int, int);
void ball_path_refresh(void);
s32 dist2_to_attacked_goal(void *, u8);
int obj_in_attacking_half(void *, u8);
u8 player_volley_power_get(u8);
s32 shot_direction_recheck(u8);
void ball_kick_reset(void);
void ball_drop_reset(void);
void sfx_play(s32);
void crowd_react_shot(void);
void match_stats_count_shot(s32, u8);
void ball_set_launch_angle(s16);
int SquareRoot0_v3();

void ball_strike_loose_at_goal(u8 id, u32 kind) {
    s32 s;
    s32 q;
    s32 sp;
    s32 x;

    sfx_play(0xB);
    if (obj_in_attacking_half(&D_800F7D28[id], id) == 0) {
        crowd_react_shot();
        match_stats_count_shot(8, id);
    }
    ball_kick_reset();
    D_800F7D28[23].heading = shot_direction_recheck(id);
    s = SquareRoot0_v3(dist2_to_attacked_goal(&D_800F7D28[23], id)) >> 9;
    if (s >= 8) {
        s = 7;
    }
    q = player_volley_power_get(id);
    if (q >= 16) {
        q = 15;
    }
    q >>= 2;
    switch (kind) {
    case 0:
        sp = D_800DC558[s + 8] * q;
        x = D_800DC598[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD60;
        sp += D_800DC558[s];
        x += D_800DC598[s];
        break;
    case 1:
        sp = D_800DC5B8[s + 8] * q;
        x = D_800DC5F8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD64;
        sp += D_800DC5B8[s];
        x += D_800DC5F8[s];
        break;
    case 2:
        sp = D_800DC618[s + 8] * q;
        x = D_800DC658[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD68;
        sp += D_800DC618[s];
        x += D_800DC658[s];
        break;
    case 3:
        sp = D_800DC678[s + 8] * q;
        x = D_800DC6B8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD6C;
        sp += D_800DC678[s];
        x += D_800DC6B8[s];
        break;
    case 4:
        sp = D_800DC6D8[s + 8] * q;
        x = D_800DC718[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD70;
        sp += D_800DC6D8[s];
        x += D_800DC718[s];
        break;
    case 5:
        sp = D_800DC738[s + 8] * q;
        x = D_800DC778[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD74;
        sp += D_800DC738[s];
        x += D_800DC778[s];
        break;
    case 6:
        sp = D_800DC798[s + 8] * q;
        x = D_800DC7D8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD78;
        sp += D_800DC798[s];
        x += D_800DC7D8[s];
        break;
    case 7:
        sp = D_800DC7F8[s + 8] * q;
        x = D_800DC838[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD7C;
        sp += D_800DC7F8[s];
        x += D_800DC838[s];
        break;
    case 8:
        sp = D_800DC858[s + 8] * q;
        x = D_800DC898[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD80;
        sp += D_800DC858[s];
        x += D_800DC898[s];
        break;
    case 9:
        sp = D_800DC8B8[s + 8] * q;
        x = D_800DC8F8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD84;
        sp += D_800DC8B8[s];
        x += D_800DC8F8[s];
        break;
    default:
        ball_drop_reset();
        break;
    }
    D_800F7D28[23].speed = sp;
    ball_set_launch_angle(x);
    ball_path_refresh();
    task_start((int)&D_80079C8C, 0x27);
}
