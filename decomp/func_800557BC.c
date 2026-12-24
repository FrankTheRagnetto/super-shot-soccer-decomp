/* special_fx_17_run - Plays the on-screen effect of special-move kind 17 (Uruguay's and Portugal's second move, probably "La Plata Dribble" / "Ocean Wave") for the team that used it, frame by frame with its sounds, until every piece has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3C1C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_17_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_trail_draw();
int shotfx_ground_ring_draw();
int shotfx_grow_spin_model_draw();
int shotfx_run_streak_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_17_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C1C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x6F8);
        *(p + 0x6F6) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x6F8);
        *(p + 0x6F6) = 2;
    } else {
        *(p + 0x6F6) = 100;
    }
    *(p + 0x36) = arg2;
    *(p + 0x6F2) = arg2;
    *(p + 0x556) = arg2;
    special_fx_17_setup(p, &s, arg1, *(p + 0x6F6));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_grow_spin_model_draw(p, s.a, *(p + 0x6F6))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ground_ring_draw(p + 0x38, s.b, *(p + 0x6F6))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_trail_draw(p + 0x558, s.c, *(p + 0x6F6))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_run_streak_draw(p + 0x628, s.d, *(p + 0x6F6))) {
                s.flags &= 0xFFF7;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x6F4), *(p + 0x6F6));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x6F4), *(p + 0x6F6));
        task_sleep(1);
        fx_timer_tick(p + 0x6F4, *(p + 0x6F6));
    }
    fx_sounds_stop_mask(u, *(p + 0x6F6));
    special_fx_end(*(p + 0x6F6));
}
