/* special_fx_26_run - Plays the on-screen effect of special-move kind 26 (Saudi Arabia, Sweden, Japan): one large effect piece plus a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3CAC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_26_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int fx26_scrolling_tiles_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_26_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CAC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x2F4);
        *(p + 0x2F2) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x2F4);
        *(p + 0x2F2) = 2;
    } else {
        *(p + 0x2F2) = 100;
    }
    *(p + 0x2EE) = arg2;
    special_fx_26_setup(p, &s, arg1, *(p + 0x2F2));
    while (1) {
        if (s.flags & 1) {
            *(p + 0x2DE) = arg2;
            if (fx26_scrolling_tiles_draw(p, s.a, *(p + 0x2F2))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0x2EE) = arg2;
            if (shotfx_rising_model_draw(p + 0x2E0, s.b, *(p + 0x2F2))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x2F0), *(p + 0x2F2));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x2F0), *(p + 0x2F2));
        task_sleep(1);
        fx_timer_tick(p + 0x2F0, *(p + 0x2F2));
    }
    fx_sounds_stop_mask(u, *(p + 0x2F2));
    special_fx_end(*(p + 0x2F2));
}
