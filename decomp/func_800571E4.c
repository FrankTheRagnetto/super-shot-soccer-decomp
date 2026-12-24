/* special_fx_25_run - Plays the on-screen effect of special-move kind 25 (the defensive wall of Slovenia, Italy and Russia): a 3D shape with an animated picture at the aimed spot and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3CA0[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int memset();
int special_fx_25_setup();
int shotfx_rising_model_draw();
int shotfx_target_model_draw();
int fx_sound_script_step();
int special_fx_frame_set();
int task_sleep();
int fx_timer_tick();
int fx_sounds_stop_mask();
int special_fx_end();

void special_fx_25_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CA0[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x30);
        *(p + 0x2E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x30);
        *(p + 0x2E) = 2;
    } else {
        *(p + 0x2E) = 100;
    }
    *(p + 0xE) = arg2;
    special_fx_25_setup(p, &s, arg1, *(p + 0x2E));
    while (1) {
        if (s.flags & 2) {
            if (shotfx_rising_model_draw(p, s.b, *(p + 0x2E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 1) {
            if (shotfx_target_model_draw(p + 0x10, s.a, *(p + 0x2E))) {
                s.flags &= 0xFFFE;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x2C), *(p + 0x2E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x2C), *(p + 0x2E));
        task_sleep(1);
        fx_timer_tick(p + 0x2C, *(p + 0x2E));
    }
    fx_sounds_stop_mask(u, *(p + 0x2E));
    special_fx_end(*(p + 0x2E));
}
