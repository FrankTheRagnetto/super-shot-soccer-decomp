/* run_turnaround_short - Makes a running player brake, play the short turning animation and set off in the new direction (a sharp turn on the way to his spot). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    s32 unk38; s32 unk3C; s32 unk40;
    u8 pad44[0x70 - 0x44];
    u8 unk70; u8 pad71[2]; u8 unk73;
    u8 pad74[0x7E - 0x74];
    s16 unk7E;
    u8 pad80[0x100 - 0x80];
} Obj;
extern s16 D_800F9560[24];
int angle_sub_signed(int, int);
void player_anim_start_turned(Obj *, int, int, int, int, int);
void task_sleep(int);

void run_turnaround_short(Obj *o, u8 idx, s16 ang)
{
    s32 flag;

    o->accel = -(o->speed / 8);
    o->heading = o->unk0A;
    if (angle_sub_signed(D_800F9560[idx], ang) > 0) {
        flag = 0;
        o->spin = o->unk0A - 0x400;
    } else {
        flag = 1;
        o->spin = o->unk0A + 0x400;
    }
    player_anim_start_turned(o, idx, 0x76, 0x100, 0x38, flag);
    while (o->unk73 < 7) {
        if (o->unk02 != o->action) {
            return;
        }
        task_sleep(1);
    }
    o->unk7E = 0xE3;
    o->heading = ang;
    o->spin = ang;
    o->accel = o->unk3C;
    o->unk2C = o->unk40;
    while (!(o->unk70 & 0x80)) {
        if (o->unk02 != o->action) {
            return;
        }
        task_sleep(1);
    }
}
