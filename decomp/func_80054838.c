/* special_fx_12_play - Plays the on-screen effect of special-shot kind 12 (the steering run) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 12 belongs to teams 13 and 32 (shots 0x24-0x25). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3BDC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_12_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ground_ring_draw();
int shotfx_run_band_draw();
int shotfx_spark_stream_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_12_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BDC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xDF4);
        *(p + 0xDF2) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xDF4);
        *(p + 0xDF2) = 2;
    } else {
        *(p + 0xDF2) = 100;
    }
    *(p + 0x626) = arg2;
    *(p + 0xDEE) = arg2;
    special_fx_12_setup(p, &s, arg1, *(p + 0xDF2));
    while (1) {
        if (s.flags & 1) {
            *(p + 0x626) = arg2;
            if (shotfx_run_band_draw(p, s.a, *(p + 0xDF2))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0x8CE) = arg2;
            if (shotfx_spark_stream_draw(p + 0x628, s.b, *(p + 0xDF2))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ground_ring_draw(p + 0x8D0, s.c, *(p + 0xDF2))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0xDF0), *(p + 0xDF2));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0xDF0), *(p + 0xDF2));
        task_sleep(1);
        fx_timer_tick(p + 0xDF0, *(p + 0xDF2));
    }
    fx_sounds_stop_mask(u, *(p + 0xDF2));
    special_fx_end(*(p + 0xDF2));
}
