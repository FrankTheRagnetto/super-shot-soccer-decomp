/* ai_onball_control - Runs a computer player who has the ball: every few frames (more often for stronger teams) decides whether to shoot, kick, pass or use a special shot and starts it, otherwise keeps choosing where to dribble and whether to sprint. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    u8  pad04[0x80 - 0x04];
    s16 unk80;
    u8  pad82[0xBF - 0x82];
    u8  unkBF;
    u8  shot_power;
    u8  padC1[2];
    u8  unkC3;
    u8  unkC4;
    u8  unkC5;
    u8  padC6[3];
    u8  unkC9;
    u8  padCA[0x100 - 0xCA];
} Obj;

typedef struct {
    s16 h0;
    u8 pad2[6];
    u8 b8;
} Side;

typedef struct {
    u16 h;
    u8 b2;
    u8 b3;
} Loc;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
} Ev;

extern Side D_800FC230;
extern Side D_800FC250;
extern u8 D_800F0E84;
extern u8 D_800F0E8C;
extern u8 D_800D1C34[];
extern u8 D_800D1C24[];
extern u8 D_800F0F42;
extern Ev D_80102850[];
extern int D_8002F4EC();
extern int D_8002F298();
extern int D_8002EDB4();

void player_task_start();
void match_event_push(u8, u8, u8);
s32 player_deep_in_attack_half(u8, u8);
int ai_ball_holder_choose_action();
s32 ai_dribble_sprint_choose(s32, u8, s16, u8);
s16 angle_turn_toward(s16, s16, s16);
u16 angle_diff(s16, s16);
int obj_in_attacking_half(void *, u8);
void kick_charge_start(u8);
void shot_power_charge_78f0(u8);
void task_sleep();
void special_onball_start();
s16 ai_dribble_direction();

int ai_onball_control(Obj *p, u8 id) {
    Loc loc;
    Side *sd;
    s32 o;
    u8 lvl;
    u8 pw;
    s32 ret;
    s32 r;
    u16 cnt;
    s16 a;

    ret = 0;
    if (id < 11) {
        sd = &D_800FC230;
    } else {
        sd = &D_800FC250;
    }
    if (--p->unkC3 == 0xFF) {
        if (id < 11) {
            lvl = D_800F0E84;
        } else {
            lvl = D_800F0E8C;
        }
        p->unkC3 = D_800D1C34[lvl];
        if (p->unk02 == 8 || p->unk02 == 0x13) {
            r = ai_ball_holder_choose_action(p, id, sd, &loc);
            switch (r) {
            case 1:
            case 3:
                p->unkBF = 0;
                p->unk02 = 0x16;
                pw = loc.b3;
                p->unk80 = loc.h;
                p->shot_power = pw;
                cnt = pw;
                player_task_start(D_8002F4EC, p, id);
                if (obj_in_attacking_half(p, id) == 0) {
                    p->unkBF = 0;
                    kick_charge_start(id);
                    while (D_800F0F42 == id) {
                        if (--cnt != 0xFFFF) {
                            shot_power_charge_78f0(id);
                        }
                        task_sleep(1);
                    }
                } else {
                    p->unkBF = 1;
                    while (D_800F0F42 == id) {
                        task_sleep(1);
                    }
                }
                task_sleep(1);
                ret = 2;
                break;
            case 2:
            case 4:
                p->unkBF = 0;
                p->unk02 = 0x16;
                p->unk80 = loc.h;
                player_task_start(D_8002F298, p, id);
                p->shot_power = loc.b3;
                while (D_800F0F42 == id) {
                    task_sleep(1);
                }
                task_sleep(1);
                ret = 1;
                break;
            case 5:
            case 6:
                o = id >= 11;
                D_80102850[o].b0 = player_deep_in_attack_half(id, o);
                D_80102850[o].b1 = 0;
                D_80102850[o].b2 = id;
                D_80102850[o].b3 = loc.b2;
                D_80102850[o].b5 = 0;
                D_80102850[o].b4 = 0;
                if (r == 5) {
                    p->unkBF = 0;
                } else {
                    p->unkBF = 0;
                }
                match_event_push(0, id, loc.b2);
                p->unk02 = 0x16;
                p->unk80 = loc.h;
                player_task_start(D_8002EDB4, p, id);
                task_sleep(loc.b3);
                while (D_800F0F42 == id) {
                    task_sleep(1);
                }
                task_sleep(1);
                ret = 1;
                break;
            case 0x80 ... 0xFF:
                special_onball_start(p, id, r & 0x7F);
                ret = 1;
                break;
            }
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (--p->unkC5 == 0xFF) {
        if (id < 11) {
            lvl = D_800F0E84;
        } else {
            lvl = D_800F0E8C;
        }
        p->unkC5 = D_800D1C24[lvl];
        a = ai_dribble_direction(p, id, sd->h0);
        if (angle_diff(p->unk80, a) >= 0x239) {
            p->unk80 = a;
        } else {
            p->unk80 = angle_turn_toward(p->unk80, a, 0xAA);
        }
        p->unkC9 = ai_dribble_sprint_choose((s32)p, id, p->unk80, sd->b8);
        task_sleep(1);
    }
    return ret;
}
