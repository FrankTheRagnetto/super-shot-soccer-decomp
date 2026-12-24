/* freekick_wall_player - Behaviour 18: a defender in the free-kick wall stands on his spot facing the ball until the kick is taken; about four times in ten he then plays a wall move, and a ball that hits him bounces off in a random direction. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    s16 unk08;
    u16 unk0A;
    u8 pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    u8 pad24[0x30 - 0x24];
    s32 speed;
    s32 accel;
    u8 pad38[0x64 - 0x38];
    s32 unk64;
    u8 pad68[0x70 - 0x68];
    u8 unk70;
    u8 pad71[0x8C - 0x71];
    s32 unk8C;
    s32 unk90;
    u8 pad94[0xA0 - 0x94];
    s32 unkA0;
    s32 unkA4;
    u8 padA8[0xBD - 0xA8];
    u8 unkBD;
    u8 padBE[0x100 - 0xBE];
} Obj;
extern Obj D_800F7D28[];
extern u8 D_800F0EE5;
extern u16 D_800F9560[];
extern u8 D_800E9624;
s32 player_action_changed();
s32 ball_within_reach();
void player_stop_stand();
u16 angle_diff(s16, s16);
u8 rand_byte(void);
int ratan2_v4();
int player_anim_start_turned();
void task_sleep();
int fixed_mul();
int ball_rebound_off_player();

void freekick_wall_player(Obj *o, u8 idx) {
    s32 x;
    s32 y;
    s16 h;
    s32 r;
    u16 v;
    u8 low;
    u16 i;
    s32 res;

    o->flags |= 0x4000;
    x = o->unkA0;
    y = o->unkA4;
    o->unk8C = x;
    o->x = x;
    o->unk90 = y;
    o->y = y;
    r = ratan2_v4(x - D_800F7D28[23].x, y - D_800F7D28[23].y);
    o->spin = r;
    o->heading = r;
    o->accel = 0;
    o->speed = 0;
    player_anim_start_turned(o, idx, 0x1E0, 0x100, 0xE3, 0);
    task_sleep(1);
    if (D_800F0EE5 != 0x17) {
        do {
            v = D_800F9560[idx];
            o->spin = v;
            o->unk0A = v;
            o->heading = v;
            h = v;
            task_sleep(1);
        } while (D_800F0EE5 != 0x17);
    }
    low = rand_byte() < 0x66;
    if (low == 1) {
        player_anim_start_turned(o, idx, 0x11E, 0x100, 0xE3, 0);
    }
    o->unkBD = 2;
    for (i = 0; i < 0x1E; i++) {
        o->unkBD++;
        res = ball_within_reach(o, idx, h);
        if (res == 1) {
            s32 t = fixed_mul(0xEEEEE, o->unk64);
            if (o->z <= D_800F7D28[23].z && D_800F7D28[23].z < t
                && (s16)angle_diff(D_800F7D28[23].heading, D_800F9560[idx]) >= 0x5C8) {
                ball_rebound_off_player(o, idx, ((rand_byte() + 0x100) * 4) & 0xFFFC, 0, res);
                D_800E9624 = 4;
            }
        }
        if (low == 0) {
            if (angle_diff(o->spin, D_800F9560[idx]) > 0x400) {
                break;
            }
        } else if (o->unk70 & 0x80) {
            break;
        }
        task_sleep(1);
    }
    player_stop_stand(o, idx);
    while (player_action_changed(o) != 1) {
        task_sleep(3);
    }
}
