/* special19_pass_chain - Special kind 19: a chain of automatic quick passes, each to the nearest team-mate further up the pitch; a human must press the pass button each time to keep it going, and it stops when nobody is ahead or a pass does not arrive. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[2];
    u8 unk2;
    u8 pad3[0xBF - 3];
    u8 unkBF;
    u8 padC0[0x100 - 0xC0];
} Obj;
typedef struct { u8 a, b, c, d, e, f; } Link6;
extern u8 D_800E9664;
extern u8 D_800F0F42;
extern u16 D_800F0FB0[];
extern u16 D_800F7910[];
extern Obj D_800F7D28[];
extern Link6 D_80102850[];
#define D_80102854 ((u8 (*)[6])0x80102854)
#define D_80102855 ((u8 (*)[6])0x80102855)
void player_task_start(s32, s32, u8);
void match_event_push(u8, u8, u8);
void pass_to_receiver_task(int, u8);
void special_shot_finish(u8);
void pass_chain_receiver_wait(void *, unsigned char);
s32 player_team_has_restart(u32);
void task_sleep();
void task_exit();
u8 nearest_teammate_ahead_find();

void special19_pass_chain(Obj *obj, u8 id) {
    s32 pidx;
    s32 side;
    u8 nw;
    s32 flag;
    s32 t;
    s32 i;

    if (id < 11) {
        pidx = -1;
        if (D_800E9664 & 1) {
            pidx = 0;
        }
        side = 0;
    } else {
        pidx = -1;
        if (D_800E9664 & 2) {
            pidx = 1;
        }
        side = 1;
    }
    while ((nw = nearest_teammate_ahead_find(id)) != 0x1F) {
        obj->unkBF = 0;
        obj->unk2 = 8;
        player_task_start((s32)pass_chain_receiver_wait, (s32)&D_800F7D28[nw], nw);
        D_80102850[side].a = 0;
        D_80102850[side].b = 0;
        D_80102850[side].c = id;
        D_80102850[side].d = nw;
        D_80102850[side].e = D_80102850[side].f = 0;
        obj->unk2 = 0x16;
        player_task_start((s32)pass_to_receiver_task, (s32)obj, id);
        match_event_push(0, id, nw);
        while (id == D_800F0F42) {
            if (player_team_has_restart(id) == -1) {
                goto end;
            }
            task_sleep(1);
        }
        flag = 0;
        if (D_800F0F42 == 0x17) {
            do {
                if (pidx >= 0) {
                    do { do { do { do { t = D_800F0FB0[pidx]; } while (0); } while (0); } while (0); t &= D_800F7910[pidx]; } while (0);
                    if (t == 0) {
                        goto skip;
                    }
                }
                flag = 1;
            skip:
                if (player_team_has_restart(id) == -1) {
                    goto end;
                }
                task_sleep(1);
            } while (D_800F0F42 == 0x17);
        }
        if (nw != D_800F0F42) {
            break;
        }
        i = 0;
        if (!flag) {
            for (; i < 15; i++) {
                if (player_team_has_restart(id) == -1) {
                    goto end;
                }
                if (pidx >= 0 && (D_800F0FB0[pidx] & D_800F7910[pidx])) {
                    flag = 1;
                    break;
                }
                task_sleep(1);
            }
            if (!flag) {
                break;
            }
        }
id = nw; do { } while (0); obj = &D_800F7D28[id];
    }
end:
    special_shot_finish(id);
    task_exit();
    nw = 0;
}
