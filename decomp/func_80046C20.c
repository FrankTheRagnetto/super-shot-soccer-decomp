/* special_shot_windup_and_shoot - The job of a player doing special shot kinds 0, 1, 2 and 6: the crowd hushes, he charges for three quarters of a second with the ball at his feet, then runs onto it and shoots at goal. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u8  pad0E[0x18 - 0x0E];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x7E - 0x38];
    s16 unk7E;
    u8  pad80[0xD1 - 0x80];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

typedef struct {
    s32 a;
    s16 b;
    u8 c;
    u8 pad7;
    u16 d;
    u16 e;
} S2AAC;

extern Obj D_800F7D28[24];
extern S2AAC D_800D2AAC;
extern s16 D_800F9560[24];

int player_reach_ball_for_kick();
int player_task_restart();
void special_shot_start();
void crowd_react_hush();
int shot_direction_get();
int player_attack_dir();
int angle_sub_signed();
int anim_speed_for_frames();
void player_anim_start_turned();
void ball_stick_to_feet();
void task_sleep();
int angle_diff();
void kick_line_up_with_ball();
u8 anim_length();
void player_shoot();
void anim_wait_end();
void player_anim_start_add_turn();

void special_shot_windup_and_shoot(Obj *arg0, u8 arg1) {
    u8 kick;
    s32 head;
    u16 s6;
    s32 sp20;
    u16 i;
    u32 neg;
    s16 s4;
    s32 fp;
    u16 ang;
    u8 n;
    s16 t;
    u16 h2;

    kick = arg0->kick;
    if (player_reach_ball_for_kick(arg0, arg1, 0xB64) == -1) {
        arg0->kick = 0x6A;
        player_task_restart(arg1);
        return;
    }
    special_shot_start(arg1, kick);
    crowd_react_hush();
    head = shot_direction_get((s32)arg0, arg1, 0);
    kick = kick / 3;
    if (kick == 2) {
        sp20 = -0x2AA;
        if (arg0->y < 0) {
            sp20 = 0x2AA;
        }
        if (player_attack_dir(arg1) != 0) {
            sp20 = (s16)-sp20;
        }
        arg0->spin = head;
    } else {
        arg0->spin = head;
    }
    D_800F7D28[23].accel = arg0->accel = -(arg0->speed / 12);
    D_800F7D28[23].speed = arg0->speed;
    D_800F7D28[23].heading = arg0->heading;
    neg = angle_sub_signed(arg0->unk0A, head) < 0;
    player_anim_start_turned(arg0, arg1, 0xC, anim_speed_for_frames(0xC, 0x2D), 0x71, neg);
    i = 0;
    do {
        ball_stick_to_feet(arg0, arg1, 0x28F5C, arg0->unk0A);
        task_sleep(1);
        i++;
    } while (i < 0x2D);
    n = D_800D2AAC.c;
    s6 = D_800D2AAC.d;
    s4 = D_800D2AAC.b;
    fp = D_800D2AAC.a;
    if (neg) {
        s32 e;
        s6 ^= 1;
        s4 = -s4;
        e = D_800D2AAC.e;
        ang = (head + e) & 0xFFF;
    } else {
        ang = (head - D_800D2AAC.e) & 0xFFF;
    }
    n -= 12;
    if (n == 0) {
        n = 1;
    }
    player_anim_start_turned(arg0, arg1, s6, 0x100, 0x71, 0x18);
    arg0->unk7E = (s16)angle_diff(ang, arg0->unk0A) / n;
    kick_line_up_with_ball(arg0, arg1, n, head, (s16)(ang + s4), fp, 1);
    arg0->heading = head;
    arg0->spin = ang;
    arg0->vz = 0;
    arg0->gravity = 0x1000;
    task_sleep(n);
    arg0->unk2C = arg0->speed = 0x23000;
    arg0->accel = -arg0->speed / (u8)((anim_length(s6) >> 1) + 1);
    player_shoot(arg0, arg1, sp20, kick);
    h2 = D_800F7D28[23].heading;
    arg0->heading = h2;
    arg0->spin = h2;
    anim_wait_end(arg0);
    t = D_800F9560[arg1];
    player_anim_start_add_turn(arg0, arg1, s6 & 1, 0x100, 0xE3, 0);
    arg0->spin = t;
    task_sleep(2);
    arg0->kick = 0x6A;
    player_task_restart(arg1);
}
