/* special_fx_01_play - Plays the on-screen effect of special-shot kind 1 (the special lob) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 1 belongs to teams 4 (record 10), 21 and 27 (shots 0x03-0x05). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3B00[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_01_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_trail_draw();
int shotfx_launch_model_draw();
int shotfx_ball_light_rays_draw();
int fx_ball_model_tumble_draw();
int fx_model_piece_draw();
int fx_side_pieces_park();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_01_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3B00[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x57C);
        *((u8 *)p + 0x57A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x57C);
        *((u8 *)p + 0x57A) = 2;
    } else {
        *((u8 *)p + 0x57A) = 100;
    }
    *((u8 *)p + 0x436) = arg2;
    special_fx_01_setup(p, &s, arg1, *((u8 *)p + 0x57A));
    while (1) {
        if (s.flags & 1) {
            *((u8 *)p + 0xA) = arg2;
            if (fx_ball_model_tumble_draw(p, s.b, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *((u8 *)p + 0x43) = arg2;
            if (shotfx_launch_model_draw((u8 *)p + 0xC, s.a, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_light_rays_draw((u8 *)p + 0x44, s.c, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (shotfx_ball_trail_draw((u8 *)p + 0x438, s.d, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            *((u8 *)p + 0x577) = arg2;
            if (fx_model_piece_draw((u8 *)p + 0x508, s.e, *((u8 *)p + 0x57A))) {
                s.flags &= 0xFFEF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x578), *((u8 *)p + 0x57A));
        if (s.flags == 0 && (r & 1)) {
            fx_side_pieces_park();
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x578), *((u8 *)p + 0x57A));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x578, *((u8 *)p + 0x57A));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x57A));
    special_fx_end(*((u8 *)p + 0x57A));
}
