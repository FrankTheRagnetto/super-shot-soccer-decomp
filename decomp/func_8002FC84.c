/* player_reach_ball_for_kick - Just before a pass, shot or special move, slows the ball and has a sprinting player catch up with it for up to 8 frames; reports failure if he loses the ball. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x30 - 0x08];
    s32 speed;
    u8  pad34[0x6E - 0x34];
    u16 unk6E;
    u8  pad70[0x100 - 0x70];
} Obj;

extern u8 D_800F0F42;
extern s32 D_800F9458;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

void ball_push_keep_dir_if_owner(u8, s32, s32);
void task_sleep(int);

s32 player_reach_ball_for_kick(Obj *arg0, u8 arg1, u32 arg2) {
    s32 s;
    s32 i;
    s32 ret;

    if (arg0->unk6E >= 0x30 && arg0->unk6E < 0x3C) {
        if (arg1 == D_800F0F42) {
            s = D_800F9458;
            if (arg0->speed < s) {
                s = arg0->speed;
            }
            ball_push_keep_dir_if_owner(arg1, s, -(s / 15));
        }
        for (i = 0; i < 8; i++) {
            if (arg1 != D_800F0F42) goto fail;
            if (arg1 != D_800F0F42) goto fail;
            if (arg1 != D_800F0F42) goto fail;
            if (arg2 >= D_800E9780[arg1]) break;
            arg0->heading = arg0->spin = D_800F9560[D_800F0F42];
            task_sleep(1);
        }
        goto ok;
fail:
        return -1;
ok:
        return 0;
    } else {
        s = D_800F9458;
        if (arg0->speed < s) {
            s = arg0->speed;
        }
        ball_push_keep_dir_if_owner(arg1, s, -(s / 10));
        return 0;
    }
}
