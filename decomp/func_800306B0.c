/* dribble_follow_through - After a dribbling touch, keeps the player running with the ball at his feet for a few frames, ending early if he loses it, changes direction or changes between running and dashing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F0F42;
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern s32 D_800F9458;
int angle_diff();
short angle_sub_signed();
void obj_predict_speed();
short angle_turn_toward();
void ball_push_keep_dir_if_owner();
void dribble_keep_ball_at_feet();
void task_sleep();

s32 dribble_follow_through(u8 *arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, u16 arg5, u16 arg6) {
    u16 i;
    u16 half;
    u32 lim;
    s32 a, b, c;
    s16 t;
    s32 v;

    half = arg5 >> 1;
    lim = arg6;
    i = arg5;
    if (arg5 > 12) {
        i = 12;
    }
    v = (s16)angle_diff(arg4, arg3);
    if (v < 0x71) {
        i = 0;
    } else {
        obj_predict_speed(arg0, half);
        a = angle_sub_signed(arg4, arg3);
        b = angle_diff(*(s16 *)(arg0 + 0xC), 0) / i;
        c = angle_sub_signed(*(s16 *)(arg0 + 0xC), 0) / i;
        i = 0;
    }
    if (arg5 != 0) do {
        if (D_800F0F42 != arg1) {
            return -1;
        }
        if (i >= half && arg2 == 2) {
            t = angle_turn_toward(*(s16 *)(arg0 + 6), D_800F9560[arg1], 0x71);
            *(s16 *)(arg0 + 4) = t;
            *(s16 *)(arg0 + 6) = t;
        }
        if (i >= lim) {
            v = D_800E9780[arg1];
            if ((u32)v < 0x19A1 && arg2 != arg0[0xC9]) {
                break;
            }
            if ((u32)v < 0x1210) {
                v = (s16)angle_diff(*(s16 *)(arg0 + 0x80), arg3);
                if (v > 0x100) {
                    if (arg1 == D_800F0F42) {
                        ball_push_keep_dir_if_owner(arg1, D_800F9458, -D_800F9458 / 15);
                        return 0;
                    }
                    break;
                }
            }
        }
        dribble_keep_ball_at_feet(arg0, arg1, arg3);
        task_sleep(1);
        i++;
    } while (i < arg5);
    return 0;
}
