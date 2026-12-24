/* run_route_leg - Keeps a player running one leg of his tactical run (a decoy or overlapping run through four points), easing his turn into the new direction, until he gets near the point or is given a new job. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x6E - 0x0E];
    u16 unk6E;
    u8 pad70[0x7E - 0x70];
    s16 unk7E;
    u8 pad80[0x100 - 0x80];
} Obj;
int task_sleep(); int angle_diff(); int angle_sub_signed(); int obj_dist2_to_target(); int angle_from_anchor();

void run_route_leg(Obj *o, s32 arg1, u8 arg2, s32 arg3, s16 arg4, s16 arg5) {
    u16 i;
    u16 a;
    u16 b;
    s16 step;
    s16 v;

    task_sleep(1);
    a = 1;
    step = angle_diff(o->unk0A, arg4);
    if (o->unk7E > 0) {
        a = (step / o->unk7E) >> 1;
    }
    if (a == 0) {
        a = 1;
    }
    b = a;
    if (angle_sub_signed(o->unk0A, arg4) > 0) {
        v = arg5;
    } else {
        v = -arg5;
    }
    step = ((s16)angle_diff(o->unk0C, v) * step) >> 11;
    step = step / a + 0x16;
    if (angle_sub_signed(o->unk0C, v) > 0) {
        step = -step;
    }
    for (i = 0; i < arg2; i++) {
        o->spin = angle_from_anchor(o);
        if (a != 0) {
            a--;
            o->unk0C += step;
            if (a == 0) {
                step >>= 2;
            }
        } else if (b != 0) {
            b--;
            o->unk0C += step;
        }
        o->heading = o->unk0A;
        task_sleep(1);
        if ((u32)obj_dist2_to_target(o) < 0x4840 || o->unk02 != o->action) {
            return;
        }
    }
    while (1) {
        o->spin = angle_from_anchor(o);
        if ((u32)obj_dist2_to_target(o) < 0x4840 || o->unk02 != o->action) {
            return;
        }
        if (a != 0) {
            a--;
            o->unk0C += step;
            if (a == 0) {
                step >>= 2;
            }
        } else if (b != 0) {
            b--;
            o->unk0C += step;
        }
        o->heading = o->unk0A;
        task_sleep(1);
    }
}

s32 player_anim_is_a_run(Obj *o) {
    if (o->unk6E < 0x24 || o->unk6E >= 0x70) {
        return 0;
    }
    return -1;
}
