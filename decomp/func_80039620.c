/* throwin_take - Behaviour 9: the player taking a throw-in holds the ball on the sideline, aims (with the pad, or by the computer's choice) and throws it short to a team-mate, short into space, long with extra power from the button, or as a special throw. */
/* INVENTED LINES: this piece compiles to the identical bytes, but some of its lines were written only to steer the compiler.
   The original source surely did not have them.
   Which: In `case 1`, the line `do { p = (Obj *)((s32)p - -off); } while (0);` (a plain read of one field of the player table, written as a pointer stepped inside a loop that runs once), and in `case 0xBC` the two locals `x` and `y` read just before the call.
   Why: Without them 374 of the 380 words come out identical, with two registers swapped. gcc gives the table and the index the same weight when it hands out registers; the do-while tips it, because a use inside a loop weighs more. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x73 - 0x38];
    u8  unk73;
    u8  pad74[0x80 - 0x74];
    s16 unk80;
    u8  pad82[0xC0 - 0x82];
    u8  shot_power;
    u8  padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[24];
extern u32 D_800EC598[][22];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800FBE5C;
extern u16 D_800F77BC[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];

void player_anim_start_turned();
void ball_hand_holder_set();
void task_sleep();
void controls_turn_set();
int pad_steer_aim();
void camera_yaw_set();
s32 throwin_turn_to_aim(Obj *, u8, s16, s32);
int pad_read_set_piece_command(Obj *, u8, u8, u16 *, s16);
void wait_players_settle();
int rand_below();
s16 ai_throwin_target_choose(Obj *, u8, u16 *, s16);
int heading_turn_limited(Obj *, s16, s16);
int rand_byte();
void camera_cutscene_end();
int fixed_mul();
int ball_dir_to_lead_point_b();
void anim_wait_frame();
void ball_hand_holder_clear_if();
void player_pass_at_restart();
void player_kick_ball();
void player_kick_charged();
void special_onball_start();
s32 player_lob_to_point(Obj *, u8, s32, s32, s32, s32);
void anim_wait_end();
int player_action_changed();

void throwin_take(Obj *arg0, u8 arg1) {
    u16 out;
    s16 ang;
    s16 tgt;
    u16 i;
    s32 k;
    s32 r;
    u8 pad;
    s32 h;
    u8 mask;

    arg0->x = D_800F7D28[23].x;
    arg0->y = D_800F7D28[23].y;
    ang = (D_800F7D28[23].y < 0) ? 0x800 : 0;
    arg0->speed = arg0->accel = 0;
    arg0->spin = arg0->unk0A = ang;
    player_anim_start_turned(arg0, arg1, 0x12, 0x100, 0xE3, 0);
    ball_hand_holder_set(arg1, 0);
    D_800F0F42 = D_800F0EE5 = arg1;
    arg0->unk80 = 0;
    task_sleep(1);
    controls_turn_set(0);
    r = 0;
    if (arg0->flags & 4) {
        arg0->shot_power = 1;
        i = 0;
        while (1) {
            if (pad_steer_aim(arg0, 0x38E) == 1 && i >= 0xF1) {
                i = 0xF0;
            }
            camera_yaw_set(arg0->unk80);
            r = throwin_turn_to_aim(arg0, arg1, ang + arg0->unk80, r);
            k = pad_read_set_piece_command(arg0, arg1, 0, &out, ang + arg0->unk80);
            if (k != 0) {
                break;
            }
            task_sleep(1);
            i++;
            if (i >= 300) {
                k = 3;
                break;
            }
        }
    } else {
        wait_players_settle(arg0, arg1);
        task_sleep(rand_below(0x1E) + 0xF);
        tgt = ai_throwin_target_choose(arg0, arg1, &out, ang);
        for (i = 0; i < 30; i++) {
            k = heading_turn_limited(arg0, 0x38E, tgt - ang);
            camera_yaw_set((s16)(ang + arg0->unk80));
            r = throwin_turn_to_aim(arg0, arg1, ang + arg0->unk80, r);
            task_sleep(1);
            if (k == 0) {
                break;
            }
        }
        if (out < 0x17) {
            k = 1;
        } else {
            k = 3;
        }
        arg0->shot_power = (rand_byte() & 7) + 9;
    }
    D_800FBE5C = 10;
    arg0->heading = arg0->spin = ang + arg0->unk80;
    switch (k) {
    case 1:
        camera_cutscene_end();
        {
            s32 off = out << 8;
            Obj *p = D_800F7D28;
            do { p = (Obj *)((s32)p - -off); } while (0);
            arg0->spin = ball_dir_to_lead_point_b((u8)out, fixed_mul(p->speed, 0x800));
        }
        if (D_800EC598[arg1][out] <= 0x28F0A3) {
            player_anim_start_turned(arg0, arg1, 0x122, 0x100, 0xE3, 0);
            anim_wait_frame(arg0, 6);
        } else {
            player_anim_start_turned(arg0, arg1, 0x124, 0x100, 0xE3, 0);
            anim_wait_frame(arg0, 0x12);
        }
        ball_hand_holder_clear_if(arg1);
        player_pass_at_restart(arg0, arg1, (u8)out, 3, 0);
        break;
    case 2:
        camera_cutscene_end();
        player_anim_start_turned(arg0, arg1, 0x122, 0x100, 0xE3, 0);
        anim_wait_frame(arg0, 4);
        arg0->shot_power = 8;
        ball_hand_holder_clear_if(arg1);
        player_kick_ball(arg0, arg1, arg0->spin, 1);
        break;
    case 3:
        camera_cutscene_end();
        player_anim_start_turned(arg0, arg1, 0x126, 0x100, 0xE3, 0);
        while (arg0->unk73 < 0x12) {
            if (arg0->flags & 4) {
                pad = arg0->flags & 3;
                if (k == 3) {
                    mask = D_800F77C4[pad];
                } else {
                    mask = D_800F7D0C[pad];
                }
                if ((mask & D_800F77BC[pad]) > 0) {
                    arg0->shot_power++;
                }
            }
            task_sleep(1);
        }
        ball_hand_holder_clear_if(arg1);
        player_kick_charged(arg0, arg1, arg0->spin & 0xFFF, 3);
        break;
    case 0xBC:
    case 0xBD:
    case 0xBE:
        special_onball_start(arg0, arg1, (k + 0x80) & 0xFF);
        arg0->heading = arg0->spin = arg0->unk80;
        player_anim_start_turned(arg0, arg1, 0x18, 0x100, 0xE3, 0);
        anim_wait_frame(arg0, 0x2A);
        ball_hand_holder_clear_if(arg1);
        {
            s32 x = D_800F7D28[out].x;
            s32 y = D_800F7D28[out].y;
            arg0->spin = player_lob_to_point(arg0, arg1, x, y, 0x6D3A0, 0);
        }
        break;
    }
    anim_wait_end(arg0);
    while (player_action_changed(arg0) != 1) {
        task_sleep(3);
    }
}
