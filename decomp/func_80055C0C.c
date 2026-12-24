/* special_fx_18_run - Plays the on-screen effect of special shot kind 18 (the curling shot of Brazil, Japan and Yugoslavia) for the team that used it, frame by frame with its sounds, until every piece has finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3C28[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_18_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_ribbon_draw();
int shotfx_rising_model_draw();
int fx_ground_disc_draw();
int fx18_wake_draw();
int fx_ground_streak_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_18_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C28[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x2AA8);
        *((u8 *)p + 0x2AA6) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x2AA8);
        *((u8 *)p + 0x2AA6) = 2;
    } else {
        *((u8 *)p + 0x2AA6) = 100;
    }
    *((u8 *)p + 0x17E) = arg2;
    *((u8 *)p + 0x9B2) = arg2;
    *((u8 *)p + 0x9C2) = arg2;
    special_fx_18_setup(p, &s, arg1, *((u8 *)p + 0x2AA6));
    while (1) {
        if (s.flags & 1) {
            if (fx_ground_disc_draw(p, s.a, *((u8 *)p + 0x2AA6))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (fx18_wake_draw((u8 *)p + 0x180, s.b, *((u8 *)p + 0x2AA6))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_rising_model_draw((u8 *)p + 0x9B4, s.c, *((u8 *)p + 0x2AA6))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_ribbon_draw((u8 *)p + 0x9C4, s.d, *((u8 *)p + 0x2AA6))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (fx_ground_streak_draw((u8 *)p + 0x1500, s.e, *((u8 *)p + 0x2AA6))) {
                s.flags &= 0xFFEF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x2AA4), *((u8 *)p + 0x2AA6));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x2AA4), *((u8 *)p + 0x2AA6));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x2AA4, *((u8 *)p + 0x2AA6));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x2AA6));
    special_fx_end(*((u8 *)p + 0x2AA6));
}
