/* dribble_stand_shield_ball - When the player in control has the ball and gives no direction, he stands still with it at his feet, and if an opponent comes up close behind him he holds him off with his body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];

int ball_stick_to_feet();
int opponent_nearest_ball();
int angle_diff();
int opponent_can_be_held_off();
int angle_between_objects();
int angle_blend_shortest();
void point_at_angle_from_obj();
void obj_anim_change();
void task_sleep();

void dribble_stand_shield_ball(Obj *obj, u8 arg1) {
    s32 idx;
    s32 n;
    s32 t;
    s16 a;

    obj->accel = 0;
    obj->speed = 0;
    ball_stick_to_feet(obj, arg1, 0x28F5C, obj->unk0A);
    n = 0x14;
    idx = opponent_nearest_ball(obj, arg1);
    if (idx != 0x1F) {
        if ((s16)angle_diff(obj->unk0A, D_800F9560[idx]) < 0x300 && opponent_can_be_held_off(idx, 1) == 1) {
            if ((u32)angle_diff(obj->unk0A, D_800F7D28[idx].heading) < 0x400) {
                D_800F7D28[idx].speed = 0;
                t = angle_between_objects(obj, idx);
                a = obj->unk0A + 0x800;
                point_at_angle_from_obj(obj, angle_blend_shortest(t, a, 8), 0x51EB8, &D_800F7D28[idx].x);
                n = 0xA;
            }
        }
    }
    obj_anim_change(obj, arg1, n, 0x100, 0xE3, 0);
    task_sleep(1);
}
