/* run_turnaround_long - Makes a running player brake, play the longer turning animation and accelerate the new way in two steps (used for turns of more than about 135 degrees). */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8 pad0C[0x2C - 0xC];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8 pad38[0x3C - 0x38];
    s32 unk3C;
    u8 pad40[0x54 - 0x40];
    s32 unk54;
    u8 pad58[0x70 - 0x58];
    u8 unk70;
    u8 pad71[2];
    u8 unk73;
    u8 pad74[0x7E - 0x74];
    s16 unk7E;
    u8 pad80[0x100 - 0x80];
} Obj;

extern s16 D_800F9560[];

int angle_sub_signed();
void player_anim_start_turned();
void task_sleep();

void run_turnaround_long(Obj *o, u8 idx, s16 angle)
{
    s32 flag;

    o->heading = o->unk0A;
    o->accel = -(o->speed / 10);
    if (angle_sub_signed(D_800F9560[idx], angle) > 0) {
        flag = 0;
        o->spin = o->unk0A - 0x400;
    } else {
        flag = 1;
        o->spin = o->unk0A + 0x400;
    }
    player_anim_start_turned(o, idx, 0x78, 0x100, 0xAA, flag);
    while (o->unk73 < 10) {
        if (o->unk02 != o->action) {
            return;
        }
        task_sleep(1);
    }
    o->unk7E = 0x38;
    o->heading = angle;
    o->spin = angle;
    o->accel = o->unk3C;
    o->unk2C = o->unk54;
    while (o->unk73 < 14) {
        if (o->unk02 != o->action) {
            return;
        }
        task_sleep(1);
    }
    o->unk7E = 0xAA;
    while (!(o->unk70 & 0x80)) {
        if (o->unk02 != o->action) {
            return;
        }
        task_sleep(1);
    }
}
