/* keeper_turn_around_run - When a running goalkeeper must head the opposite way, makes him brake and pivot, then sets off at full run in the new direction, unless he has to react to the ball. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x3C - 0x38];
    s32 unk3C;
    u8  pad40[0x54 - 0x40];
    s32 unk54;
    u8  pad58[0x70 - 0x58];
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    u8  pad74[0x7E - 0x74];
    s16 unk7E;
    u8  pad80[0x100 - 0x80];
} Obj;

int angle_sub_signed();
void player_anim_start_turned();
int keeper_watch_and_react();
void task_sleep();

void keeper_turn_around_run(Obj *obj, u8 idx, s16 ang)
{
    int side;

    obj->heading = obj->unk0A;
    obj->accel = -(obj->speed / 10);
    if (angle_sub_signed(obj->unk0A, ang) > 0) {
        side = 0;
        obj->spin = obj->unk0A - 0x400;
    } else {
        side = 1;
        obj->spin = obj->unk0A + 0x400;
    }
    player_anim_start_turned(obj, idx, 0x78, 0x100, 0xAA, side);
    while (obj->unk73 < 10) {
        if (keeper_watch_and_react(obj, idx, 1) == 1) {
            return;
        }
    }
    obj->unk7E = 0x38;
    obj->heading = ang;
    obj->spin = ang;
    obj->accel = obj->unk3C;
    obj->unk2C = obj->unk54;
    while (obj->unk73 < 14) {
        if (keeper_watch_and_react(obj, idx, 1) == 1) {
            return;
        }
    }
    obj->unk7E = 0xAA;
    while (!(obj->unk70 & 0x80)) {
        if (keeper_watch_and_react(obj, idx, 1) == 1) {
            return;
        }
        task_sleep(1);
    }
}
