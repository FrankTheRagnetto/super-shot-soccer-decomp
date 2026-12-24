/* ai_ball_holder_choose_action - Decides what a computer player with the ball does next: a special shot first, otherwise shoot, charged kick or pass as allowed by his team's behaviour record, or keep dribbling. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

int func_80041450();
int func_80041D74();
int func_8004448C();
int func_80042390();
int func_80042668();
int func_80042818();
int func_80042CB8();

u8 func_80040B84(void *obj, u8 side, u8 *src, void *arg3) {
    u8 buf[0x20];
    int r;

    r = func_80041450(obj, side);
    if (r != 0x6A) {
        return (u8)r | 0x80;
    }
    buf[2] = src[2];
    buf[3] = src[3];
    buf[4] = src[4];
    buf[5] = src[5];
    buf[6] = src[6];
    buf[7] = src[7];
    if (buf[2] != 0 && func_80041D74(obj, side, buf, arg3) == 0) {
        return 1;
    }
    if (func_8004448C(obj, side) == 0) {
        return 0;
    }
    if (buf[6] != 0 && func_80042390(obj, side, buf, arg3) == 0) {
        return 2;
    }
    if (buf[5] != 0 && func_80042668(obj, side, buf, arg3) == 0) {
        return 3;
    }
    if (buf[4] != 0 && func_80042818(obj, side, buf, arg3) == 0) {
        return 4;
    }
    if (buf[3] != 0 && func_80042CB8(obj, side, buf, arg3) == 0) {
        return 6;
    }
    return 0;
}
