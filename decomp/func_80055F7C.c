/* special_fx_19_run - Plays the effect of special-move kind 19, the special pass (France, Croatia, Belgium; probably "Tricolor Beam" / "Adriatic Flash" / "Blue Bird"): a glowing ribbon on the ball and, each time the pass is kicked, a rising shape on the kicker with the team sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3C40[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
extern u8 D_800FC3E8;
extern u8 D_800FC3E9;
extern u8 D_80102842;
extern u8 D_80102843;
int task_sleep();
int special_fx_end();
int special_fx_19_setup();
int fx_timer_tick();
int special_fx_frame_set();
int special_fx_19_sound();
int shotfx_ball_ribbon_draw();
int fx_shooter_piece_start();
int fx_shooter_rising_model_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_19_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    u8 *q;
    u8 *q2;
    s32 u;
    s32 r;

    s = D_800D3C40[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xB50);
        *(p + 0xB4E) = 1;
        q = &D_800FC3E8;
        q2 = &D_80102842;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xB50);
        *(p + 0xB4E) = 2;
        q = &D_800FC3E9;
        q2 = &D_80102843;
    } else {
        *(p + 0xB4E) = 100;
        q = 0;
    }
    special_fx_19_setup(p, &s, arg1, *(p + 0xB4E));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_ball_ribbon_draw(p, s.a, *(p + 0xB4E))) {
                s.flags &= 0xFFFE;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0xB4C), *(p + 0xB4E));
        if (q != 0 && *q != 0) {
            fx_shooter_piece_start(p + 0xB3C, s.b, *q2);
            special_fx_19_sound(arg3, *(p + 0xB4E));
            *q = 0;
        }
        fx_shooter_rising_model_draw(p + 0xB3C, s.b, *(p + 0xB4E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0xB4C), *(p + 0xB4E));
        task_sleep(1);
        fx_timer_tick(p + 0xB4C, *(p + 0xB4E));
    }
    fx_sounds_stop_mask(u, *(p + 0xB4E));
    special_fx_end(*(p + 0xB4E));
}
