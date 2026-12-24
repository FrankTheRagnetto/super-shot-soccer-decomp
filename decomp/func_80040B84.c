/* ai_ball_holder_choose_action - Decides what a computer player with the ball does next: a special shot first, otherwise shoot, charged kick or pass as allowed by his team's behaviour record, or keep dribbling. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

int ai_special_shot_try();
int ai_shot_choose();
int ai_path_to_keeper_clear();
int ai_cross_into_box();
int ai_clearance_choose();
int ai_long_ball_choose();
int ai_pass_choose();

u8 ai_ball_holder_choose_action(void *obj, u8 side, u8 *src, void *arg3) {
    u8 buf[0x20];
    int r;

    r = ai_special_shot_try(obj, side);
    if (r != 0x6A) {
        return (u8)r | 0x80;
    }
    buf[2] = src[2];
    buf[3] = src[3];
    buf[4] = src[4];
    buf[5] = src[5];
    buf[6] = src[6];
    buf[7] = src[7];
    if (buf[2] != 0 && ai_shot_choose(obj, side, buf, arg3) == 0) {
        return 1;
    }
    if (ai_path_to_keeper_clear(obj, side) == 0) {
        return 0;
    }
    if (buf[6] != 0 && ai_cross_into_box(obj, side, buf, arg3) == 0) {
        return 2;
    }
    if (buf[5] != 0 && ai_clearance_choose(obj, side, buf, arg3) == 0) {
        return 3;
    }
    if (buf[4] != 0 && ai_long_ball_choose(obj, side, buf, arg3) == 0) {
        return 4;
    }
    if (buf[3] != 0 && ai_pass_choose(obj, side, buf, arg3) == 0) {
        return 6;
    }
    return 0;
}
