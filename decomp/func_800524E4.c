/* special_fx_03_play - Plays the on-screen effect of special-shot kind 3 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 3 belongs to teams 4 (slot 2), 6 (slot 1) and 24 (shots 0x09-0x0B). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3B30[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_03_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_gather_sprites_draw();
int shotfx_ball_flash_draw();
int shotfx_ball_trail_draw();
int shotfx_ball_sparkcloud_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_03_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B30[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x440);
        *(p + 0x43E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x440);
        *(p + 0x43E) = 2;
    } else {
        *(p + 0x43E) = 100;
    }
    *(p + 0x2D) = arg2;
    special_fx_03_setup(p, &s, arg1, *(p + 0x43E));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_ball_flash_draw(p, s.a, *(p + 0x43E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_gather_sprites_draw(p + 0x30, s.b, *(p + 0x43E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_sparkcloud_draw(p + 0x268, s.d, *(p + 0x43E))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_trail_draw(p + 0x198, s.c, *(p + 0x43E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x43C), *(p + 0x43E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x43C), *(p + 0x43E));
        task_sleep(1);
        fx_timer_tick(p + 0x43C, *(p + 0x43E));
    }
    fx_sounds_stop_mask(u, *(p + 0x43E));
    special_fx_end(*(p + 0x43E));
}
