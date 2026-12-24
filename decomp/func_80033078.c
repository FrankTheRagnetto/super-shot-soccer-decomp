/* jog_back_facing_ball - When the slow-moving player in control without the ball is asked to go backwards while facing the ball, he backs away keeping his eyes on it, then turns and runs; if he is not facing the ball he just turns round. */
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
    char pad38[0x3C - 0x38];
    s32 unk3C;
    s32 unk40;
    char pad44[0x80 - 0x44];
    s16 unk80;
    char pad82[0xC9 - 0x82];
    u8 unkC9;
} Obj;

extern s16 D_800F9560[];
int angle_diff();
void run_turnaround();
void run_straight_move();
void obj_anim_change();
void player_anim_start_turned();
void task_sleep();
void player_stop_stand();

void jog_back_facing_ball(Obj *arg0, u8 arg1) {
    s16 temp_s3;
    u16 i;
    int r;

    temp_s3 = arg0->unk80;
    r = angle_diff(arg0->unkA, D_800F9560[arg1]);
    if (arg1) {
        i = 0; /* artificial: a dead store behind a branch; it only ends the basic block after the call */
    }
    if ((s16)r >= 0x239) {
        run_turnaround(arg0, arg1);
        run_straight_move(arg0, arg1, arg0->unk80, 0x30, 0x180, 4, 0xFF);
        return;
    }
    obj_anim_change(arg0, arg1, 0x52, 0x133, 0xE3, 0);
    arg0->unk6 = temp_s3 + 0x800;
    arg0->unk4 = temp_s3;
    arg0->unk30 = 0x8000;
    arg0->unk2C = 0x12000;
    arg0->unk34 = 0x2000;
    task_sleep(8);
    i = 0;
    do {
        if ((s16)angle_diff(arg0->unk80, temp_s3) > 0x100 || arg0->unkC9 != 1) {
            player_stop_stand(arg0, arg1);
            return;
        }
        task_sleep(1);
        i++;
    } while (i < 0x16);
    arg0->unk34 = arg0->unk3C;
    arg0->unk2C = arg0->unk40;
    player_anim_start_turned(arg0, arg1, 0x34, 0x180, 0xE3, 0);
    arg0->unk6 = temp_s3;
    i = 0;
    do {
        if ((s16)angle_diff(arg0->unk80, temp_s3) > 0x100) {
            return;
        }
        if (arg0->unkC9 != 1) {
            return;
        }
        task_sleep(1);
        i++;
    } while (i < 9);
}
