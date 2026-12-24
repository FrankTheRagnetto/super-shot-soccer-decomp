/* lunge_tackle_contact_step - Each frame of a lunging tackle, checks if the tackler reaches the ball: if so he steals it, knocks the carrier over sideways, cancels the carrier team's special move and keeps the ball at his own feet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 unk06;
    s16 unk08; s16 unk0A;
    u8 pad0C[0x20 - 0x0C];
    s32 z; s32 vz; s32 gravity;
    u8 pad2C[0xBE - 0x2C];
    u8 unkBE;
    u8 padBF[0x100 - 0xBF];
} Obj;
extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
typedef struct { u8 unk0; u8 unk1; u8 unk2; } Team3;
extern Team3 D_800FC374[];
int ball_dist2_to_foot();
int angle_diff();
int angle_between_objects();
int special_shot_interrupt();
int player_gain_ball();
int angle_sub_signed();
void player_knocked_down_by_tackle(u8, u8, s16, s32, s32);
int special_shot_finish();
int tackle_foul_roll();
int ball_stick_to_feet_facing();

void lunge_tackle_contact_step(Obj *arg0, u8 arg1, u8 arg2) {
    u32 d;
    s16 a;
    s16 b;
    s16 h;
    u8 t;
    s32 r;
    u8 c;

    if (arg2 != 0x17 && D_800F0F42 != 0 && D_800F0F42 != 0xB && D_800F7D28[23].z <= 0x44444) {
        if (D_800F0F42 != arg1) {
            d = ball_dist2_to_foot(arg1, D_800F0F42);
            a = angle_diff(arg0->unk0A, D_800F7D28[D_800F0F42].unk0A);
            b = angle_diff(D_800F9560[arg1], angle_between_objects(arg0, arg2));
            if ((a > 0x200 || b > 0x200)
                && ((arg0->unkBE & 4) || d < 0xB64 || (d < D_800E9780[D_800F0F42] && d < 0x1210))) {
                special_shot_interrupt(arg2);
                player_gain_ball(arg0, 5, arg1);
                arg0->unk06 = arg0->unk0A;
                if (arg2 != 0 && arg2 != 0xB && D_800E9780[arg2] < 0x7A61) {
                    h = D_800F7D28[arg2].unk0A;
                    r = angle_sub_signed(h, D_800F9560[arg1]);
                    player_knocked_down_by_tackle(arg1, arg2, (r < 0) ? h + 0x2AA : h - 0x2AA, 0, 1);
                    t = arg1 >= 11;
                    c = D_800FC374[t].unk0;
                    if (c != 0x1A && c != 0x1F && c != 0x20) {
                        special_shot_finish(arg1);
                    }
                    tackle_foul_roll(arg0, arg1, arg2);
                }
                D_800F7D28[23].vz = -0x1000;
                D_800F7D28[23].gravity = 0x199;
                ball_stick_to_feet_facing(arg0, arg1, 0x28F5C);
            }
        } else {
            ball_stick_to_feet_facing(arg0, D_800F0F42, 0x28F5C);
        }
    }
}
