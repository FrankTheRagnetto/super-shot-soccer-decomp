/* special_tackle_charge_hit - For the charging-tackle special (kind 22), checks whether the charging player has reached anyone: then he slows down, the ball is knocked loose if that player had it, and outfield players are knocked over. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x30 - 0x08];
    s32 speed;
    s32 accel;
    u8  pad38[0xBD - 0x38];
    u8  unkBD;
    u8  padBE[0x100 - 0xBE];
} Obj;

extern u32 D_800EC598[][22];
extern u8 D_800F0F42;
extern Obj D_800F7D28[];

void tackle_foul_roll();
void ball_deflect_off_player();
int angle_diff();
void player_knocked_over_hit();

s32 special_tackle_charge_hit(Obj *arg0, u8 arg1, u8 arg2) {
    s32 a3;

    if (arg2 == 0x17 || D_800EC598[arg1][arg2] >= 0x19A1) {
        return 0;
    } else {
        if (D_800F7D28[arg2].unk02 != 0x17 && arg0->unkBD == 0) {
            arg0->accel = -(arg0->speed / 4);
            arg0->unkBD = 4;
            if (D_800F0F42 == arg2) {
                tackle_foul_roll(arg0, arg1, arg2);
                ball_deflect_off_player(arg0, arg1, arg0->heading, 0);
            }
            if (arg2 != 0 && arg2 != 0xB) {
                a3 = ((s16)angle_diff(arg0->heading, D_800F7D28[D_800F0F42].spin) > 0x400) ? 6 : 7;
                player_knocked_over_hit(arg1, arg2, arg0->heading, a3, 0, 1);
            }
            return 1;
        }
    }
    return 0;
}
