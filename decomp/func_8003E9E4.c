/* human_offball_input - Reads the human player's controller while he does not have the ball: runs him toward a loose ball by himself or where the pad points, and starts a tackle, a block, a special move or a first-time shot, pass or kick when a button asks for it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 action; u8 pad3[0x15]; s32 x, y, z; u8 pad24[0xC]; s32 speed; u8 pad34[0x4C];
    s16 unk80; u8 pad82[0x3E]; u8 unkC0, unkC1, unkC2; u8 padC3[6]; u8 unkC9; u8 padCA[2]; s32 unkCC;
    u8 unkD0; u8 padD1[7]; s32 unkD8, unkDC; u8 padE0[0x20];
} Obj;
typedef struct { s32 x, y; } V2;
typedef struct { u8 a, b; s16 c; } T;
extern Obj D_800F7D28[];
extern u16 D_800FB58C, D_800FB536;
extern u8 D_800F0EE5, D_800F0F42, D_800F7C71, D_800F7C5A, D_800F7C5C;
extern s8 D_800FB573;
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern u16 D_800E9750[];
u8 special_shot_family_get(u8);
u16 angle_diff(s16, s16);
void loose_ball_meeting_point();
s16 angle_from_point(void *, s32, s32);
s32 obj_dist_to_point(void *, s32, s32);
int pad_direction_world();
u8 human_defend_steer();
int pad_read_defence_command();
void special_offball_move_start();
int auto_tackle_in_reach();
u8 pad_read_loose_ball_command();
int first_time_shot_move_find(void *, u8, T *);
int first_time_kick_move_find(void *, u8, T *, s32);
int first_time_pass_move_find(void *, u8, u8, T *, int);
int pass_heading_or_cross();
int pad_direction_or_facing();
u8 pass_target_find();
void player_task_start();
void task_sleep();
void D_80035264();
void D_800344E4();
void D_8003FA58();
void D_80034824();
void first_time_shot_move_run();
void first_time_pass_move_run();
void first_time_kick_move_run();

s32 human_offball_input(Obj *o, u8 id, u8 arg2, u8 arg3)
{
    V2 pos;
    T t;
    s32 ret;
    void (*fn)();
    s32 ang;
    u8 act;
    u8 f;
    u8 n;
    u8 lv;
    u8 side;
    s32 c;
    s32 d;
    s32 sp;
    u32 q;
    u8 o1;
    u8 o2;

    ret = 0;
    if (o->action == 0x15 || o->action == 0x1B || special_shot_family_get(id) == 0x13) {
        return 0;
    }
    if (arg3 != 1) {
        if (o->unkD0 != 0) {
            o->unkD0--;
        }
        act = 0;
        f = 0;
        side = id >= 11;
        if ((side << 5) + 6 == D_800FB58C) {
            o->unkD0 = 0;
            act = 1;
        }
        if ((D_800F0EE5 == 0x17 || D_800FB573 == 1) && act == 0) {
            f = 1;
            if (id < 11) {
                n = D_800F7C5C;
            } else {
                n = D_800F7C5A;
            }
            if (n < 23 && D_800E9780[id] < D_800E9780[n]) {
                angle_diff(D_800F9560[id], D_800E9750[id]);
                if (ang < 0x5C7) {
                    f = 0;
                }
            }
        }
        lv = 0;
        if (f == 1) {
            loose_ball_meeting_point(&pos, o, id);
            o->flags |= 0x1000;
            o->unkD8 = pos.x;
            o->unkDC = pos.y;
            o->unk80 = angle_from_point(o, pos.x, pos.y);
            d = obj_dist_to_point(o, pos.x, pos.y);
            sp = o->speed;
            if (sp == 0) {
                lv = 1;
            } else {
                if (D_800F7D28[23].speed <= 0x13FFF) {
                    s32 lim = 0x369CF;
                    s32 z;
                    do {
                        z = D_800F7D28[23].z;
                    } while (0);
                    if (z <= lim) {
                        lv = 2;
                        goto set;
                    }
                }
                q = d / sp;
                lv = q > 8;
                if (q > 12) {
                    lv = 2;
                }
            }
        } else {
            s32 k;
            o->flags &= 0xEFFF;
            k = pad_direction_world(arg2);
            if (k >= 0) {
                lv = human_defend_steer(o, id, k, arg2, act);
            }
        }
set:
        o->unkC9 = lv;
        if (D_800FB536 != 9) {
            goto end;
        }
        if (D_800F0F42 < 23) {
            act = 0x1B;
            c = pad_read_defence_command(o, id, arg2);
            switch (c) {
            case 1:
                fn = D_80035264;
                ret = 1;
                break;
            case 2:
                fn = D_800344E4;
                ret = 1;
                break;
            case 3:
                fn = D_8003FA58;
                ret = 1;
                break;
            case 0x80 ... 0xFF:
                special_offball_move_start(o, id, c & 0x7F);
                break;
            }
            if (ret == 0 && auto_tackle_in_reach(o, id) == 0) {
                fn = D_80034824;
                ret = 1;
            }
            goto done;
        }
    }
    act = 0x15;
    c = pad_read_loose_ball_command(id, arg2);
    if (c > 0) {
        switch (c) {
        case 1:
            if (first_time_shot_move_find(o, id, &t) == 0) {
                fn = first_time_shot_move_run;
                ret = 1;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 2:
            n = pass_target_find(o, id, pad_direction_or_facing(o));
            if (first_time_pass_move_find(o, id, n, &t, 0xB33) == 0) {
                fn = first_time_pass_move_run;
                ret = 1;
                o->unkC2 = n;
                o->unkCC = 0;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 3:
            if (first_time_kick_move_find(o, id, &t, pass_heading_or_cross(o, id)) == 0) {
                fn = first_time_kick_move_run;
                ret = 1;
                o->unkC0 = t.a;
                o->unkC1 = t.b;
                o->unk80 = t.c;
            }
            break;
        case 0x80 ... 0xFF:
            special_offball_move_start(o, id, c & 0x7F);
            break;
        }
    }
done:
    if (ret == 1) {
        if (o->action < 9 || o->action == 0x13 || o->action == 0x14) {
            o->action = act;
            player_task_start(fn, o, id);
            o1 = D_800F0EE5;
            o2 = D_800F7C71;
            task_sleep(1);
            if (act == 0x15) {
                while (act == o->action && o1 == D_800F0EE5 && o2 == D_800F7C71 && o->unkC1 != 0) {
                    task_sleep(1);
                }
            } else {
                while (act == o->action && o1 == D_800F0EE5 && o2 == D_800F7C71 && !(o->flags & 0x2000)) {
                    task_sleep(1);
                }
            }
        } else {
            task_sleep(1);
        }
    }
end:
    return ret;
}
