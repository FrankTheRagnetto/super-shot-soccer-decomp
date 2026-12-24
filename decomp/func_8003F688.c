/* human_pass_button - When the human presses pass with the ball, passes to the best team-mate in the direction of the pad, or into space if there is nobody there. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8 pad04[0xBF - 0x04];
    u8 unkBF;
    u8 padC0[0x100 - 0xC0];
} Obj;

typedef struct { u8 a; u8 b; u8 side; u8 who; u8 e; u8 f; } Shot;

extern Shot D_80102850[];
extern u16 D_800F7910[];
extern u16 D_800F77BC[];
extern u8 D_800F0F42;
extern void D_8002EDB4();
extern void D_8002EE78();

int pad_direction_or_facing();
u32 pass_target_find();
u8 player_deep_in_attack_half();
void player_task_start();
void match_event_push();
void task_sleep();

void human_pass_button(Obj *obj, u8 side, u8 pad) {
    u32 who;
    u16 *a;

    obj->unkBF = 0;
    who = pass_target_find(obj, side, pad_direction_or_facing());
    if (who < 0x17) {
        D_80102850[pad].a = player_deep_in_attack_half(side, who);
        D_80102850[pad].b = 0;
        D_80102850[pad].side = side;
        D_80102850[pad].who = who;
        D_80102850[pad].f = 0;
        D_80102850[pad].e = 0;
        obj->unk02 = 0x16;
        player_task_start(D_8002EDB4, obj, side);
        match_event_push(0, side, who);
        a = &D_800F7910[pad];
        do {
            if (D_800F0F42 != side) {
                goto end;
            }
            task_sleep(1);
        } while (*a & D_800F77BC[pad]);
    } else {
        obj->unk02 = 0x16;
        player_task_start(D_8002EE78, obj, side);
    }
    while (D_800F0F42 == side) {
        task_sleep(1);
    }
end:
    task_sleep(1);
}
