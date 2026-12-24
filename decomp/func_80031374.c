/* dribble_start_touch - When the player in control starts running with the ball from almost standing, he taps it ahead in the chosen direction and runs after it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    char pad0[4];
    u16 unk4;
    s16 unk6;
    char pad8[2];
    s16 unkA;
    char padC[0x2C - 0xC];
    s32 unk2C;
    char pad30[4];
    s32 unk34;
    char pad38[0x48 - 0x38];
    s32 unk48;
    s32 unk4C;
    char pad50[0x6B - 0x50];
    u8 unk6B;
    char pad6C[0x80 - 0x6C];
    s16 unk80;
} Obj;
extern u16 D_800F9560[];
void player_steer_to_ball_trail();
void player_anim_start_turned();
void task_sleep();
void dribble_push_ball_ahead();
void dribble_follow_through();

void dribble_start_touch(Obj *arg0, u8 arg1) {
    s32 var_s3;
    s16 temp_s2;
    s16 temp_s4;

    var_s3 = 0x29;
    temp_s2 = arg0->unk80;
    temp_s4 = arg0->unkA;
    if (arg0->unk6B == 0) {
        var_s3 = 0x28;
    }
    arg0->unk6 = temp_s2;
    player_steer_to_ball_trail(arg0, arg1, 4, 0, 0);
    player_anim_start_turned(arg0, arg1, 0x24, 0x180, 0xE3, var_s3);
    task_sleep(3);
    arg0->unk4 = D_800F9560[arg1];
    arg0->unk2C = arg0->unk4C;
    arg0->unk34 = arg0->unk48;
    dribble_push_ball_ahead(arg0, arg1, temp_s2, 0xF, 0x1CCC, 0x28F5C);
    dribble_follow_through(arg0, arg1, 1, temp_s2, temp_s4, 0x10, 8);
}
