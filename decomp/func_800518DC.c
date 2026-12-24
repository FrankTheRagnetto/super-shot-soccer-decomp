/* special_fx_00_play - Plays the on-screen effect of special-shot kind 0 (probably the plain special power shot) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 0 belongs to teams 12, 20 (record 8) and 34 (shots 0x00-0x02). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; u8 g; u8 h; } S4;

extern S4 D_800D3AE0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_00_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_flash_draw();
int shotfx_ball_follow_model_draw();
int shotfx_ball_ribbon_draw();
int shotfx_ball_model_draw();
int shotfx_launch_model_draw();
int shotfx_ball_light_rays_draw();
int fx00_debris_draw();
int fx_ground_streak_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_00_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3AE0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x3210);
        *(p + 0x320E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x3210);
        *(p + 0x320E) = 2;
    } else {
        *(p + 0x320E) = 100;
    }
    *(p + 0x2D) = arg2;
    *(p + 0xFF6) = arg2;
    *(p + 0x1C66) = arg2;
    special_fx_00_setup(p, &s, arg1, *(p + 0x320E));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_ball_flash_draw(p, s.a, *(p + 0x320E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ball_ribbon_draw(p + 0x74, s.b, *(p + 0x320E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_follow_model_draw(p + 0x30, s.d, *(p + 0x320E))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_model_draw(p + 0xBB0, s.c, *(p + 0x320E))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 32) {
            if (shotfx_ball_light_rays_draw(p + 0xC04, s.f, *(p + 0x320E))) {
                s.flags &= 0xFFDF;
            }
        }
        if (s.flags & 16) {
            *(p + 0xC03) = arg2;
            if (shotfx_launch_model_draw(p + 0xBCC, s.e, *(p + 0x320E))) {
                s.flags &= 0xFFEF;
            }
        }
        if (s.flags & 64) {
            if (fx00_debris_draw(p + 0xFF8, s.g, *(p + 0x320E))) {
                s.flags &= 0xFFBF;
            }
        }
        if (s.flags & 128) {
            if (fx_ground_streak_draw(p + 0x1C68, s.h, *(p + 0x320E))) {
                s.flags &= 0xFF7F;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x320C), *(p + 0x320E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x320C), *(p + 0x320E));
        task_sleep(1);
        fx_timer_tick(p + 0x320C, *(p + 0x320E));
    }
    fx_sounds_stop_mask(u, *(p + 0x320E));
    special_fx_end(*(p + 0x320E));
}
