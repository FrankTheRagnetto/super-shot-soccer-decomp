/* special_fx_20_run - Plays the on-screen effect of special-move kind 20 (a set-piece move of Korea and Ecuador, probably "Seoul Tower" / "Andes Throw"): a rising 3D shape, a glowing trail behind the ball and a third 3D piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3C4C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_20_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_trail_draw();
int shotfx_rising_model_draw();
int fx_model_grow_stretch_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_20_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C4C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x124);
        *(p + 0x122) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x124);
        *(p + 0x122) = 2;
    } else {
        *(p + 0x122) = 100;
    }
    *(p + 0xE) = arg2;
    *(p + 0x11E) = arg2;
    special_fx_20_setup(p, &s, arg1, *(p + 0x122));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_rising_model_draw(p, s.a, *(p + 0x122))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ball_trail_draw(p + 0x10, s.b, *(p + 0x122))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (fx_model_grow_stretch_draw(p + 0xE0, s.c, *(p + 0x122))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x120), *(p + 0x122));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x120), *(p + 0x122));
        task_sleep(1);
        fx_timer_tick(p + 0x120, *(p + 0x122));
    }
    fx_sounds_stop_mask(u, *(p + 0x122));
    special_fx_end(*(p + 0x122));
}
