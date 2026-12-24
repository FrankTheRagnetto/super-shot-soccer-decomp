/* special_fx_33_run - Plays the common follow-up effect at the ball after a special shot ends (bursts of flying bits around where the ball is), with its sounds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3D08[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_33_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_debris_burst_draw();
int shotfx_spin_model_at_ball_draw();
int fx_side_pieces_park();
int fx33_debris_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_33_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3D08[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x1A38);
        *((u8 *)p + 0x1A36) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x1A38);
        *((u8 *)p + 0x1A36) = 2;
    } else {
        *((u8 *)p + 0x1A36) = 100;
    }
    *((u8 *)p + 0xEB) = arg2;
    *((u8 *)p + 0x96A) = arg2;
    *((u8 *)p + 0x11CE) = arg2;
    *((u8 *)p + 0x1A32) = arg2;
    special_fx_33_setup(p, &s, arg1, *((u8 *)p + 0x1A36));
    fx_side_pieces_park();
    while (1) {
        if (s.flags & 1) {
            if (shotfx_debris_burst_draw(p, s.a, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_spin_model_at_ball_draw((u8 *)p + 0xEC, s.b, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (fx33_debris_draw((u8 *)p + 0x108, s.c, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (fx33_debris_draw((u8 *)p + 0x96C, s.d, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFF7;
            }
        }
        if (s.flags & 16) {
            if (fx33_debris_draw((u8 *)p + 0x11D0, s.e, *((u8 *)p + 0x1A36))) {
                s.flags &= 0xFFEF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x1A34), *((u8 *)p + 0x1A36));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x1A34), *((u8 *)p + 0x1A36));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x1A34, *((u8 *)p + 0x1A36));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x1A36));
    special_fx_end(*((u8 *)p + 0x1A36));
}
