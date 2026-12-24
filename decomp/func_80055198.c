/* special_fx_15_play - Plays the on-screen effect of special-shot kind 15 (the charge that knocks over everyone close) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 15 belongs to teams 17 and 30 (shots 0x2D-0x2E). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S6;

extern S6 D_800D3C08[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int memset();
int special_fx_15_setup();
int fx_ground_disc_draw();
int shotfx_ground_puffs_draw();
int shotfx_ground_ring_draw();
int fx_sound_script_step();
int special_fx_frame_set();
int task_sleep();
int fx_timer_tick();
int fx_sounds_stop_mask();
int special_fx_end();

void special_fx_15_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S6 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C08[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x720);
        *(p + 0x71E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x720);
        *(p + 0x71E) = 2;
    } else {
        *(p + 0x71E) = 100;
    }
    *(p + 0x17E) = arg2;
    *(p + 0x1F8) = arg2;
    *(p + 0x71A) = arg2;
    special_fx_15_setup(p, &s, arg1, *(p + 0x71E));
    while (1) {
        if (s.flags & 1) {
            if (fx_ground_disc_draw(p, s.a, *(p + 0x71E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ground_puffs_draw(p + 0x180, s.b, *(p + 0x71E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ground_ring_draw(p + 0x1FC, s.c, *(p + 0x71E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x71C), *(p + 0x71E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x71C), *(p + 0x71E));
        task_sleep(1);
        fx_timer_tick(p + 0x71C, *(p + 0x71E));
    }
    fx_sounds_stop_mask(u, *(p + 0x71E));
    special_fx_end(*(p + 0x71E));
}
