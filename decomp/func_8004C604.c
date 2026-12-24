/* player_pass_to_teammate - The player turns toward a team-mate, plays the passing move and passes the ball to him; this is the normal pass when he has the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x73 - 0x20];
    u8  unk73;
    u8  pad74[0x100 - 0x74];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F7C71;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;

int ratan2_v4();
int angle_sub_signed();
void player_anim_start_turned();
void task_sleep();
void ball_touch_record();
void match_event_push();
void ball_pass_to_player();

void player_pass_to_teammate(Obj *arg0, u8 arg1, u16 arg2) {
    s32 x;
    s32 y;
    s16 ang;

    x = D_800F7D28[arg2].x;
    y = D_800F7D28[arg2].y - arg0->y;
    if (arg0->x < 0) {
        x += 0xB17E4;
    } else {
        x -= 0xB17E4;
    }
    ang = ratan2_v4(-x, -y);
    if (angle_sub_signed(arg0->spin, ang) > 0) {
        player_anim_start_turned(arg0, arg1, 0x7E, 0x100, 0xE3, 0);
    } else {
        player_anim_start_turned(arg0, arg1, 0x7E, 0x100, 0x71, 1);
    }
    arg0->heading = ang;
    arg0->spin = ang;
    task_sleep(1);
    while (arg0->unk73 < 9) {
        task_sleep(1);
    }
    D_800F7C71 = arg1;
    ball_touch_record(arg0, arg1, 0, 0);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    match_event_push(1, arg1, (u8)arg2);
    ball_pass_to_player((u8)arg2, 0x12000);
}
