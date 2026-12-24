/* player_freeze_during_special7 - During a special shot of kind 7, every other player stands still facing the ball; if the ball comes at one of them within reach and at body height, it bounces off him in a random direction and he stumbles. (name and description are a best reading, not yet confirmed) */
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
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    u8  pad24[0x30 - 0x24];
    s32 speed;
    s32 accel;
    u8  pad38[0x64 - 0x38];
    s32 unk64;
    u8  pad68[0xBD - 0x68];
    u8  unkBD;
    u8  padBE[0x100 - 0xBE];
} Obj;

extern u8 D_800E9624;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];

void player_anim_start_turned();
int special_kind7_active();
int ball_within_reach();
int fixed_mul();
int angle_diff();
int rand_byte();
void ball_rebound_off_player();
void player_stumble();
void task_sleep();
void player_stop_stand();
void player_task_restart();

void player_freeze_during_special7(Obj *arg0, u8 arg1) {
    u16 t;
    s16 h;
    s32 r;

    arg0->accel = 0;
    arg0->speed = 0;
    arg0->heading = arg0->unk0A = arg0->spin = t = D_800F9560[arg1];
    h = t;
    player_anim_start_turned(arg0, arg1, 0x1C, 0x100, 0xE3, 0);
    while (special_kind7_active() == 0) {
        arg0->unkBD = 4;
        if (ball_within_reach(arg0, arg1, h) == 1) {
            r = fixed_mul(0xEEEEE, arg0->unk64);
            if (arg0->z <= D_800F7D28[23].z
                && D_800F7D28[23].z < r
                && (s16)angle_diff(D_800F7D28[23].heading, D_800F9560[arg1]) >= 0x5C8) {
                ball_rebound_off_player(arg0, arg1, (rand_byte() + 0x100) * 4 & 0xFFFC, 0, 0);
                D_800E9624 = 4;
                player_stumble(arg0, arg1, 4);
            }
        }
        task_sleep(1);
    }
    player_stop_stand(arg0, arg1);
    player_task_restart(arg1);
}
