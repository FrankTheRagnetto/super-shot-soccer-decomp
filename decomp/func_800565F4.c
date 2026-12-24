/* special_fx_21_run - Plays the on-screen effect of special-move kind 21 (a no-ball move of Korea, Portugal and Mexico, probably "Tiger Charge" / "Shark Splash" / "Sidewinder"): a 3D piece plus a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3C60[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_21_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int shotfx_spark_stream_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_21_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C60[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x2BC);
        *(p + 0x2BA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x2BC);
        *(p + 0x2BA) = 2;
    } else {
        *(p + 0x2BA) = 100;
    }
    *(p + 0x2A6) = arg2;
    *(p + 0x2B6) = arg2;
    special_fx_21_setup(p, &s, arg1, *(p + 0x2BA));
    while (1) {
        if (s.flags & 1) {
            *(p + 0x2A6) = arg2;
            if (shotfx_spark_stream_draw(p, s.a, *(p + 0x2BA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_rising_model_draw(p + 0x2A8, s.b, *(p + 0x2BA))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x2B8), *(p + 0x2BA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x2B8), *(p + 0x2BA));
        task_sleep(1);
        fx_timer_tick(p + 0x2B8, *(p + 0x2BA));
    }
    fx_sounds_stop_mask(u, *(p + 0x2BA));
    special_fx_end(*(p + 0x2BA));
}
