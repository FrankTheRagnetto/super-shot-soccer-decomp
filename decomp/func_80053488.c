/* special_fx_07_play - Plays the on-screen effect of special-shot kind 7 (the freeze shot: very fast flat drive) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 7 belongs to team 8 (record 5) and team 33 (record 1), both in slot 6 (shots 0x15-0x16). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; u8 g; u8 h; } S8;

extern S8 D_800D3B7C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_07_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_sparkle_draw();
int shotfx_ball_ribbon_draw();
int shotfx_ball_light_rays_draw();
int fx_ball_glow_step();
int shotfx_screen_flash();
int fx_ground_streak_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_07_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B7C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x24FC);
        *((u8 *)p + 0x24FA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x24FC);
        *((u8 *)p + 0x24FA) = 2;
    } else {
        *((u8 *)p + 0x24FA) = 100;
    }
    *((u8 *)p + 0xB4A) = arg2;
    *((u8 *)p + 0xB52) = arg2;
    *((u8 *)p + 0xF52) = arg2;
    special_fx_07_setup(p, &s, arg1, *((u8 *)p + 0x24FA));
    while (1) {
        if (s.flags & 4) {
            if (shotfx_ball_ribbon_draw((u8 *)p + 0x8, s.b, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (fx_ball_glow_step((u8 *)p + 0xB44, s.c, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (fx_ball_glow_step((u8 *)p + 0xB4C, s.d, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFEF;
            }
        }
        if (s.flags & 32) {
            if (shotfx_ball_sparkle_draw((u8 *)p + 0xB54, s.e, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFDF;
            }
        }
        if (s.flags & 1) {
            if (shotfx_screen_flash(p, s.a, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 128) {
            if (shotfx_ball_light_rays_draw((u8 *)p + 0xB60, s.g, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFF7F;
            }
        }
        if (s.flags & 2) {
            if (fx_ground_streak_draw((u8 *)p + 0xF54, s.h, *((u8 *)p + 0x24FA))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x24F8), *((u8 *)p + 0x24FA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x24F8), *((u8 *)p + 0x24FA));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x24F8, *((u8 *)p + 0x24FA));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x24FA));
    special_fx_end(*((u8 *)p + 0x24FA));
}
