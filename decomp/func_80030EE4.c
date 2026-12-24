/* dribble_stop_trap_ball - When the player in control lets go of the direction while running with the ball, he catches up with it, stops it under his foot and comes to a halt. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

void ball_forecast_get(u16, void *);
s16 angle_from_point(void *, s32, s32);
s32 obj_dist_to_point(void *, s32, s32);
void player_stop_stand(void *, u8);
s16 angle_turn_toward(s16, s16, s16);
void ball_stop_if_owner(u8);
void ball_push_if_owner(u8, s16, s32, s32);
void ball_push_keep_dir_if_owner(u8, int, int);
void anim_wait_end(void *);
u8 run_cycle_phase(void *);
int player_anim_start_turned();
int task_sleep();
int obj_predict_position();
int fixed_mul();
int rsin();
int rcos_v3();

extern Obj D_800F7D28[24];
extern Obj D_800F9428;
extern u8 D_800F0EE5;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

void dribble_stop_trap_ball(Obj *arg0, u8 arg1) {
    s32 a[4];
    s32 b[2];
    s16 h;
    s16 t;
    s32 r;
    s32 i;
    s32 q;
    s32 n;

    if (arg0->speed < D_800F7D28[23].speed || arg0->speed > 0x19000) {
        while (1) {
            ball_forecast_get(4, a);
            h = angle_turn_toward(arg0->spin, D_800F9560[arg1], 0x71);
            arg0->heading = h;
            arg0->spin = h;
            if ((a[0] >> 12) * (a[0] >> 12) + (a[1] >> 12) * (a[1] >> 12) < 0x4840) break;
            if (D_800E9780[arg1] < 0x1210) break;
            if (D_800F0EE5 != arg1) return;
            arg0->accel = 0x1000;
            task_sleep(1);
        }
        player_anim_start_turned(arg0, arg1, 0x70, 0x100, 0xE3, run_cycle_phase(arg0) < 0xC);
        arg0->accel = -(arg0->speed / 6);
        obj_predict_position(b, arg0, 6);
        b[0] -= fixed_mul(rsin(arg0->heading), 0x28F5C);
        b[1] -= fixed_mul(rcos_v3(arg0->heading), 0x28F5C);
        t = angle_from_point(&D_800F9428, b[0], b[1]);
        ball_push_if_owner(arg1, t, obj_dist_to_point(&D_800F9428, b[0], b[1]) / 6, 0);
        task_sleep(6);
        ball_stop_if_owner(arg1);
        anim_wait_end(arg0);
        player_stop_stand(arg0, arg1);
        ball_stop_if_owner(arg1);
        task_sleep(1);
    } else {
        ball_push_keep_dir_if_owner(arg1, D_800F7D28[23].speed, -D_800F7D28[23].speed / 8);
        task_sleep(1);
        ball_forecast_get(7, a);
        r = obj_dist_to_point(arg0, a[0], a[1]);
        if (r > 0x28F5C) {
            r -= 0x28F5C;
            n = arg0->speed * 8 - r;
            arg0->accel = -(n / 28);
        } else {
            n = arg0->speed;
            arg0->accel = -(n / 7);
        }
        i = 0;
        if (D_800E9780[arg1] >= 0x640) {
            do {
                task_sleep(1);
                i++;
                if (i >= 7) break;
            } while (D_800E9780[arg1] >= 0x640);
        }
        player_stop_stand(arg0, arg1);
        D_800F7D28[23].accel = 0;
        D_800F7D28[23].speed = 0;
    }
}
