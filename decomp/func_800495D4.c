/* special_steer_run - Special kind 12: the player runs with the ball in special mode and keeps steering, with the pad if human or toward the goal if computer, until the special ends. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8 pad04[0x80 - 0x04];
    s16 unk80;
    u8 pad82[0xC9 - 0x82];
    s8 unkC9;
    u8 padCA[0xD1 - 0xCA];
    u8 kick;
    u8 padD2[0x100 - 0xD2];
} Obj;

void special12_charge_run();
void player_task_start();
void special_shot_start();
void ball_touch_record();
int pad_direction_world();
int angle_turn_toward();
void task_sleep();
s16 angle_from_attacked_goal();
int player_attack_dir();
int ai_dribble_direction();
void special_shot_finish();

void special_steer_run(Obj *obj, u8 side, u8 kick) {
    s16 v;
    u16 flags;
    s32 pad;

    obj->kick = kick;
    obj->unk02 = 0x1C;
    player_task_start(special12_charge_run, obj, side);
    special_shot_start(side, kick);
    ball_touch_record(obj, side, 0, 3);
    flags = obj->flags;
    obj->unkC9 = 2;
    if (flags & 4) {
        pad = flags & 3;
        while (kick == obj->kick || obj->unk02 == 0x1C) {
            s32 r = pad_direction_world(pad);
            if (r > 0) {
                obj->unk80 = angle_turn_toward(obj->unk80, r, 0x38);
            }
            task_sleep(1);
        }
    } else {
        while (kick == obj->kick) {
            v = angle_from_attacked_goal(obj, side);
            if (player_attack_dir(side) == 0) {
                v = -v;
            }
            obj->unk80 = angle_turn_toward(obj->unk80, ai_dribble_direction(obj, side, v), 0x38);
            task_sleep(1);
        }
    }
    special_shot_finish(side);
    obj->kick = 0x6A;
}
