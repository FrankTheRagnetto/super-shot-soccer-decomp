/* special_fx_10_play - Plays the on-screen effect of special-shot kind 10 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 10 belongs to teams 4, 20 and 29, slot 1 (shots 0x1E-0x20). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3BBC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_10_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ground_ring_draw();
int shotfx_circling_wall_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_10_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BBC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xE0C);
        *(p + 0xE0A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xE0C);
        *(p + 0xE0A) = 2;
    } else {
        *(p + 0xE0A) = 100;
    }
    *(p + 0x472) = arg2;
    *(p + 0x8E6) = arg2;
    *(p + 0xE06) = arg2;
    special_fx_10_setup(p, &s, arg1, *(p + 0xE0A));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_circling_wall_draw(p, s.a, *(p + 0xE0A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_circling_wall_draw(p + 0x474, s.b, *(p + 0xE0A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ground_ring_draw(p + 0x8E8, s.c, *(p + 0xE0A))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0xE08), *(p + 0xE0A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0xE08), *(p + 0xE0A));
        task_sleep(1);
        fx_timer_tick(p + 0xE08, *(p + 0xE0A));
    }
    fx_sounds_stop_mask(u, *(p + 0xE0A));
    special_fx_end(*(p + 0xE0A));
}
