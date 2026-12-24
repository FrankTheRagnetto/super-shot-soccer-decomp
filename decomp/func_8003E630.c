/* human_onball_input - Reads the human player's controller while he has the ball: turns him smoothly toward the d-pad direction, notes when he wants to sprint, and starts a shot, pass, charged kick or special shot when the matching button is pressed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    char pad0[2];
    u8 unk2;
    char pad3[0x80 - 0x3];
    s16 unk80;
    char pad82[0xC9 - 0x82];
    u8 unkC9;
} Obj;

extern u16 D_800F77BC[];
extern u16 D_800F77C0[];
extern u16 D_800F7C50[];

int special_shot_family_get();
int pad_direction_world();
int angle_diff();
int angle_turn_toward();
int stub_return_zero();
int pad_read_onball_command();
int human_shoot_button();
int human_pass_button();
int shot_power_charge();
int special_onball_start();

s32 human_onball_input(Obj *arg0, u8 arg1, u8 arg2) {
    s32 ret;
    s32 v;
    s16 d;

    ret = 0;
    if (special_shot_family_get(arg1) == 0x13) {
        return 0;
    }
    v = pad_direction_world(arg2);
    if (v < 0) {
        arg0->unkC9 = 0;
    } else {
        d = angle_diff(arg0->unk80, v);
        if (arg0->unkC9 == 0 || d >= 0x472) {
            arg0->unk80 = v;
        } else {
            arg0->unk80 = angle_turn_toward(arg0->unk80, v, 0xE3);
        }
        arg0->unkC9 = 1;
        if (stub_return_zero(arg1) == 0) {
            if ((D_800F77C0[arg2] & D_800F77BC[arg2]) || (D_800F77BC[arg2] & (D_800F7C50[arg2] | 4)) == D_800F7C50[arg2]) {
                arg0->unkC9 = 2;
            }
        }
    }
    if (arg0->unk2 == 8 || arg0->unk2 == 0x13) {
        s32 k = pad_read_onball_command(arg1, arg2);
        if (k > 0) {
            ret = 1;
            switch (k) {
            case 1:
                human_shoot_button(arg0, arg1, arg2);
                break;
            case 2:
                human_pass_button(arg0, arg1, arg2);
                break;
            case 3:
                shot_power_charge(arg0, arg1, arg2);
                break;
            case 0x80 ... 0xFF:
                special_onball_start(arg0, arg1, k & 0x7F);
                break;
            }
        }
    }
    return ret;
}
