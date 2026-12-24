/* special_fx_06_play - Plays the on-screen effect of special-shot kind 6 (the bouncing shot) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 6 belongs to teams 1, 2 (record 8) and 5 (shots 0x12-0x14). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3B68[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_06_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_gather_sprites_draw();
int shotfx_ball_flash_draw();
int shotfx_ball_trail_draw();
int bounce_shot_burst_draw();
int bounce_shot_fx_active();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_06_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B68[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xA58);
        *(p + 0xA56) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xA58);
        *(p + 0xA56) = 2;
    } else {
        *(p + 0xA56) = 100;
    }
    *(p + 0x981) = arg2;
    *(p + 0x7E8) = arg2;
    special_fx_06_setup(p, &s, arg1, *(p + 0xA56));
    while (1) {
        if (s.flags & 1) {
            bounce_shot_burst_draw(p, s.a, *(p + 0xA56));
        }
        if (s.flags & 4) {
            if (shotfx_gather_sprites_draw(p + 0x7EC, s.b, *(p + 0xA56))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ball_flash_draw(p + 0x954, s.c, *(p + 0xA56))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_trail_draw(p + 0x984, s.d, *(p + 0xA56))) {
                s.flags &= 0xFFF7;
            }
        }
        if (!bounce_shot_fx_active()) {
            s.flags &= 0xFFFE;
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0xA54), *(p + 0xA56));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0xA54), *(p + 0xA56));
        task_sleep(1);
        fx_timer_tick(p + 0xA54, *(p + 0xA56));
    }
    fx_sounds_stop_mask(u, *(p + 0xA56));
    special_fx_end(*(p + 0xA56));
}
