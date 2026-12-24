/* special_fx_02_play - Plays the on-screen effect of special-shot kind 2 (a special shot aimed off to one side) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 2 belongs to teams 11 and 19 (shots 0x06-0x07). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3B18[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_02_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_gather_sprites_draw();
int shotfx_ball_flash_draw();
int shotfx_ball_trail_draw();
int fx_side_pieces_park();
int fx02_model_orbit_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_02_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B18[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x2FC);
        *((u8 *)p + 0x2FA) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x2FC);
        *((u8 *)p + 0x2FA) = 2;
    } else {
        *((u8 *)p + 0x2FA) = 100;
    }
    *((u8 *)p + 0x2D) = arg2;
    *((u8 *)p + 0x2AC) = arg2;
    *((u8 *)p + 0x2F4) = arg2;
    special_fx_02_setup(p, &s, arg1, *((u8 *)p + 0x2FA));
    while (1) {
        if (s.flags & 2) {
            if (shotfx_ball_trail_draw((u8 *)p + 0x30, s.b, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 1) {
            if (shotfx_ball_flash_draw(p, s.a, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 4) {
            if (shotfx_gather_sprites_draw((u8 *)p + 0x100, s.c, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (fx02_model_orbit_draw((u8 *)p + 0x268, s.d, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (fx02_model_orbit_draw((u8 *)p + 0x2B0, s.e, *((u8 *)p + 0x2FA))) {
                s.flags &= 0xFFEF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x2F8), *((u8 *)p + 0x2FA));
        if (s.flags == 0 && (r & 1)) {
            fx_side_pieces_park();
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x2F8), *((u8 *)p + 0x2FA));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x2F8, *((u8 *)p + 0x2FA));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x2FA));
    special_fx_end(*((u8 *)p + 0x2FA));
}
