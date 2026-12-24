/* special_fx_28_run - Plays the effect of special-move kind 28 (Senegal, Ireland, Ecuador): a row of 30 small pieces, a rising shape, a 3D piece, sparkles around the ball and one more piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3CD0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_28_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int shotfx_ball_sparkcloud_draw();
int shotfx_run_band_draw();
int shotfx_spark_stream_draw();
int fx28_falling_bits_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_28_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CD0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xE38);
        *((u8 *)p + 0xE36) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xE38);
        *((u8 *)p + 0xE36) = 2;
    } else {
        *((u8 *)p + 0xE36) = 100;
    }
    *((u8 *)p + 0x37C) = arg2;
    *((u8 *)p + 0x38E) = arg2;
    *((u8 *)p + 0x636) = arg2;
    *((u8 *)p + 0xE32) = arg2;
    special_fx_28_setup(p, &s, arg1, *((u8 *)p + 0xE36));
    while (1) {
        if (s.flags & 1) {
            if (fx28_falling_bits_draw(p, s.a, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_rising_model_draw((u8 *)p + 0x380, s.b, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            *((u8 *)p + 0x636) = arg2;
            if (shotfx_spark_stream_draw((u8 *)p + 0x390, s.c, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_sparkcloud_draw((u8 *)p + 0x638, s.d, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            *((u8 *)p + 0xE32) = arg2;
            if (shotfx_run_band_draw((u8 *)p + 0x80C, s.e, *((u8 *)p + 0xE36))) {
                s.flags &= 0xFFEF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0xE34), *((u8 *)p + 0xE36));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0xE34), *((u8 *)p + 0xE36));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0xE34, *((u8 *)p + 0xE36));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0xE36));
    special_fx_end(*((u8 *)p + 0xE36));
}
