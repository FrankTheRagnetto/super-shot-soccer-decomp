/* special_fx_04_play - Plays the on-screen effect of special-shot kind 4 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 4 belongs to teams 16, 18 and 23 (shots 0x0C-0x0E). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } SE;

extern SE D_800D3B44[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_04_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_gather_sprites_draw();
int shotfx_ball_flash_draw();
int shotfx_sprite_trail_draw();
int fx_anchor_point_update();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_04_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B44[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x5CC);
        *(p + 0x5CA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x5CC);
        *(p + 0x5CA) = 2;
    } else {
        *(p + 0x5CA) = 100;
    }
    *(p + 0x48) = arg2;
    *(p + 0x215) = arg2;
    *(p + 0x260) = arg2;
    *(p + 0x42D) = arg2;
    *(p + 0x45D) = arg2;
    special_fx_04_setup(p, &s, arg1, *(p + 0x5CA));
    while (1) {
        fx_anchor_point_update(p, s.a, *(p + 0x5CA));
        if (s.flags & 1) {
            if (shotfx_sprite_trail_draw(p + 0x4C, s.b, *(p + 0x5CA))) {
                s.flags &= 0xFFFE;
            }
        }
        fx_anchor_point_update(p + 0x218, s.c, *(p + 0x5CA));
        if (s.flags & 2) {
            if (shotfx_sprite_trail_draw(p + 0x264, s.d, *(p + 0x5CA))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_flash_draw(p + 0x430, s.e, *(p + 0x5CA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_gather_sprites_draw(p + 0x460, s.f, *(p + 0x5CA))) {
                s.flags &= 0xFFF7;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x5C8), *(p + 0x5CA));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x5C8), *(p + 0x5CA));
        task_sleep(1);
        fx_timer_tick(p + 0x5C8, *(p + 0x5CA));
    }
    fx_sounds_stop_mask(u, *(p + 0x5CA));
    special_fx_end(*(p + 0x5CA));
}
