/* special_fx_08_play - Plays the on-screen effect of special-shot kind 8 (the special pass, effect drawn on the receiver) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 8 belongs to teams 14, 15 and 22 (record 8) (shots 0x18-0x1A). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; u8 g; u8 h; } S4;

extern S4 D_800D3B90[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_08_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_gather_sprites_draw();
int shotfx_ball_flash_draw();
int shotfx_ball_trail_draw();
int shotfx_pass_target_lines_draw();
int shotfx_ball_sparkcloud_draw();
int fx08_model_rise_draw();
int fx08_model_to_receiver_draw();
int fx08_quad_gather_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_08_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B90[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x69C);
        *(p + 0x69A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x69C);
        *(p + 0x69A) = 2;
    } else {
        *(p + 0x69A) = 100;
    }
    *(p + 0x195) = arg2;
    *(p + 0x4CA) = arg2;
    *(p + 0x528) = arg2;
    *(p + 0x296) = arg2;
    special_fx_08_setup(p, &s, arg1, *(p + 0x69A));
    while (1) {
        if (s.flags & 4) {
            if (shotfx_ball_flash_draw(p + 0x168, s.c, *(p + 0x69A))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_gather_sprites_draw(p, s.d, *(p + 0x69A))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 1) {
            if (shotfx_ball_trail_draw(p + 0x198, s.a, *(p + 0x69A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_pass_target_lines_draw(p + 0x268, s.b, *(p + 0x69A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 16) {
            if (shotfx_ball_sparkcloud_draw(p + 0x298, s.e, *(p + 0x69A))) {
                s.flags &= 0xFFEF;
            }
        }
        if (s.flags & 32) {
            if (fx08_model_rise_draw(p + 0x46C, s.f, *(p + 0x69A))) {
                s.flags &= 0xFFDF;
            }
        }
        if (s.flags & 64) {
            if (fx08_model_to_receiver_draw(p + 0x4CC, s.g, *(p + 0x69A))) {
                s.flags &= 0xFFBF;
            }
        }
        if (s.flags & 128) {
            if (fx08_quad_gather_draw(p + 0x52C, s.h, *(p + 0x69A))) {
                s.flags &= 0xFF7F;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x698), *(p + 0x69A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x698), *(p + 0x69A));
        task_sleep(1);
        fx_timer_tick(p + 0x698, *(p + 0x69A));
    }
    fx_sounds_stop_mask(u, *(p + 0x69A));
    special_fx_end(*(p + 0x69A));
}
