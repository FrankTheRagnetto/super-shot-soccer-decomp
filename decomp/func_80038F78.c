/* player_meet_incoming_ball - Behaviour 7: the player runs to where a moving ball will arrive, waits for it and controls it, giving up as soon as someone else gets it. (name and description are a best reading, not yet confirmed) */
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
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x6C - 0x20];
    u8  unk6C;
    u8  pad6D[0xD1 - 0x6D];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F7C71;
extern u8 D_800F0F42;
extern s16 D_800F9560[24];

void ai_first_time_shot_wait();
int run_to_ball_arrival_spot();
unsigned int obj_dist2_to_point();
int take_ball_passing_by();
void player_return_to_routine();
void task_sleep();
int player_action_changed();

void player_meet_incoming_ball(Obj *obj, u8 idx)
{
    s32 pos[2];
    int st;
    u16 i;
    u8 n;
    u8 last;

    last = D_800F7C71;
top:
    if (D_800F7D28[23].kick != 0x6A) {
        ai_first_time_shot_wait(obj, idx);
    }
    st = run_to_ball_arrival_spot(obj, idx, 2);
    if (st == 0) {
        pos[0] = obj->x;
        pos[1] = obj->y;
    }
    n = D_800F7D28[23].unk6C + 5;
    for (i = 0; i < n; i++) {
        if (st == 0 && obj_dist2_to_point(obj, pos[0], pos[1]) >= 0xB65) {
            goto top;
        }
        if (take_ball_passing_by(obj, idx) == 1) {
            break;
        }
        if (obj->action == 0x19) {
            break;
        }
        if (D_800F0F42 != 0x17 || last != D_800F7C71) {
            player_return_to_routine(obj, idx);
            break;
        }
        if (st == 1) {
            obj->heading = obj->spin = D_800F9560[idx];
        }
        task_sleep(1);
    }
    while (player_action_changed(obj) != 1) {
        task_sleep(1);
    }
}
