/* dribble_start_sharp_turn - When a standing player with the ball is pushed hard to one side, he starts dribbling with a sharp turn, carrying the ball round and spinning past an opponent standing right in his way. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    char pad0[4];
    s16 unk4;
    s16 unk6;
    char pad8[2];
    s16 unkA;
    char padC[0x2C - 0xC];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    char pad38[0x4C - 0x38];
    s32 unk4C;
    char pad50[0x80 - 0x50];
    s16 unk80;
} Obj;
typedef struct {
    char pad0[4];
    s16 unk4;
    char pad6[0x18 - 0x6];
    s32 pos[6];
    s32 unk30;
    char pad34[0x100 - 0x34];
} Player;

extern Player D_800F7D28[];
extern s16 D_800F9560[];

s32 angle_sub_signed();
s32 angle_midpoint();
s32 opponent_nearest_ball();
s32 angle_diff();
s32 angle_between_objects();
s32 angle_blend_shortest();
void point_at_angle_from_obj();
void ball_stop_if_owner();
void player_anim_start_turned();
void anim_wait_frame();
void anim_wait_end();
void dribble_push_ball_ahead();
void dribble_follow_through();

void dribble_start_sharp_turn(Obj *arg0, u8 arg1) {
    s16 temp_s3;
    s16 temp_s7;
    s32 temp_s6;
    s32 idx;
    s16 d;

    temp_s3 = arg0->unk80;
    temp_s7 = arg0->unkA;
    temp_s6 = angle_sub_signed(arg0->unk6, temp_s3) > 0;
    idx = opponent_nearest_ball(arg0, arg1);
    d = angle_diff(arg0->unkA, D_800F9560[idx]);
    if (idx != 0x1F && d < 0x300) {
        if ((u32)angle_diff(arg0->unkA, D_800F7D28[idx].unk4) < 0x400) {
            D_800F7D28[idx].unk30 = 0;
            point_at_angle_from_obj(arg0, angle_blend_shortest(angle_between_objects(arg0, idx), (s16)(arg0->unkA + 0x800), 8), 0x51EB8, D_800F7D28[idx].pos);
        }
    }
    arg0->unk30 = 0x8000;
    arg0->unk4 = arg0->unk6 = temp_s3;
    arg0->unk34 = 0x1000;
    arg0->unk2C = arg0->unk4C;
    ball_stop_if_owner(arg1);
    player_anim_start_turned(arg0, arg1, 0x60, 0x180, 0x4F, temp_s6);
    anim_wait_frame(arg0, 6);
    dribble_push_ball_ahead(arg0, arg1, temp_s3, 0xC, 0x1CCC, 0x369D0);
    anim_wait_end(arg0);
    player_anim_start_turned(arg0, arg1, 0x24, 0x180, 0xE3, temp_s6 + 0xC);
    arg0->unk4 = arg0->unk6 = temp_s3;
    dribble_follow_through(arg0, arg1, 1, temp_s3, (s16)angle_midpoint(temp_s3, temp_s7), 8, 8);
}
