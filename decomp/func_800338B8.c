/* run_pose_hold_while_dashing - Points a player in his new running direction, starts the matching running pose and keeps it for a few frames while the sprint input stays held and nothing changes; used when a defender runs at the ball carrier. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    u8 pad08[0x2C - 0x08];
    s32 unk2C;
    s32 speed;
    s32 accel;
    s32 unk38;
    u8 pad3C[0x50 - 0x3C];
    s32 unk50;
    s32 unk54;
    u8 pad58[0x6E - 0x58];
    u16 unk6E;
    u8 pad70[0x80 - 0x70];
    s16 unk80;
    u8 pad82[0xC9 - 0x82];
    u8 unkC9;
    u8 padCA[0x100 - 0xCA];
} Obj;

extern int run_anim_matching_start_frame(Obj *, int);
extern void player_anim_start_turned(Obj *, int, int, int, int, int);
extern int angle_diff(int, int);
extern void task_sleep(int);

void run_pose_hold_while_dashing(Obj *obj, u8 arg1, u16 anim, u16 count)
{
    s16 h;
    u16 i;

    h = obj->unk80;
    obj->spin = h;
    obj->heading = h;
    if (obj->speed < obj->unk38) {
        obj->speed = obj->unk38;
    }
    obj->accel = obj->unk50;
    obj->unk2C = obj->unk54;
    if (anim == 0x38) {
        if ((obj->unk6E & 0xFFFE) != 0x38) {
            player_anim_start_turned(obj, arg1, 0x38, 0x1D9, 0xE3, run_anim_matching_start_frame(obj, 0x38));
        }
    } else if (anim != obj->unk6E) {
        player_anim_start_turned(obj, arg1, anim, 0x1D9, 0xE3, run_anim_matching_start_frame(obj, (signed char)anim));
    }
    for (i = 0; i < count; i++) {
        if ((s16)angle_diff(obj->unk80, h) > 0x100) return;
        if (obj->unkC9 != 2) return;
        if (obj->unk02 != obj->action) return;
        task_sleep(1);
    }
}
