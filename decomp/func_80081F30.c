/* keeper_turn_around_jog - When a jogging goalkeeper must head the opposite way, makes him brake and pivot, then sets off jogging in the new direction, unless he has to react to the ball. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad0[4];
    s16 unk04;
    s16 unk06;
    u8 pad8[2];
    s16 unk0A;
    u8 padC[0x2C - 0xC];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 pad38[4];
    s32 unk3C;
    s32 unk40;
    u8 pad44[0x70 - 0x44];
    u8 unk70;
    u8 pad71[2];
    u8 unk73;
    u8 pad74[0x7E - 0x74];
    s16 unk7E;
} Ob;

extern s16 D_800F9560[24];
int angle_sub_signed();
void player_anim_start_turned();
int keeper_watch_and_react();
void anim_wait_end();
void task_sleep();

void keeper_turn_around_jog(Ob *obj, u8 arg1, s16 arg2)
{
    s32 neg;

    obj->unk34 = -(obj->unk30 / 8);
    obj->unk04 = obj->unk0A;
    if (angle_sub_signed(D_800F9560[arg1], arg2) > 0) {
        neg = 0;
        obj->unk06 = obj->unk0A - 0x400;
    } else {
        neg = 1;
        obj->unk06 = obj->unk0A + 0x400;
    }
    player_anim_start_turned(obj, arg1, 0x76, 0x100, 0x38, neg);
    while (obj->unk73 < 7) {
        if (keeper_watch_and_react(obj, arg1, 1) == 1) {
            return;
        }
    }
    obj->unk7E = 0xE3;
    obj->unk04 = arg2;
    obj->unk06 = arg2;
    obj->unk34 = obj->unk3C;
    obj->unk2C = obj->unk40;
    anim_wait_end(obj);
    while (!(obj->unk70 & 0x80)) {
        if (keeper_watch_and_react(obj, arg1, 1) == 1) {
            return;
        }
        task_sleep(1);
    }
}
