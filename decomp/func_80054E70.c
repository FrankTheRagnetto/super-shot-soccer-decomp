/* special_fx_14_play - Plays the on-screen effect of special-shot kind 14 (a special during which the ball is hidden) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 14 belongs to teams 10, 27 (record 9) and 34, slot 1 (shots 0x2A-0x2C). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3BF4[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_14_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ground_ring_draw();
int shotfx_spark_stream_draw();
int fx14_flipbook_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_14_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BF4[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x810);
        *(p + 0x80E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x810);
        *(p + 0x80E) = 2;
    } else {
        *(p + 0x80E) = 100;
    }
    *(p + 0x2A6) = arg2;
    *(p + 0x2EB) = arg2;
    *(p + 0x80A) = arg2;
    special_fx_14_setup(p, &s, arg1, *(p + 0x80E));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_spark_stream_draw(p, s.a, *(p + 0x80E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (fx14_flipbook_draw(p + 0x2A8, s.b, *(p + 0x80E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ground_ring_draw(p + 0x2EC, s.c, *(p + 0x80E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x80C), *(p + 0x80E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x80C), *(p + 0x80E));
        task_sleep(1);
        fx_timer_tick(p + 0x80C, *(p + 0x80E));
    }
    fx_sounds_stop_mask(u, *(p + 0x80E));
    special_fx_end(*(p + 0x80E));
}
