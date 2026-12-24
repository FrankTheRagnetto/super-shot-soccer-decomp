/* special_fx_32_run - Plays the effect of special-move kind 32 (Paraguay, Germany, Tunisia): two flat pictures and one more piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3ACC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_32_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_fullscreen_flash_draw();
int fx32_picture_zoom_draw();
int fx32_picture_spin_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_32_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3ACC[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x70);
        *(p + 0x6E) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x70);
        *(p + 0x6E) = 2;
    } else {
        *(p + 0x6E) = 100;
    }
    *(p + 0x6) = arg2;
    *(p + 0xE) = arg2;
    special_fx_32_setup(p, &s, arg1, *(p + 0x6E));
    while (1) {
        if (s.flags & 1) {
            if (fx32_picture_zoom_draw(p, s.a, *(p + 0x6E))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (fx32_picture_spin_draw(p + 0x8, s.b, *(p + 0x6E))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_fullscreen_flash_draw(p + 0x10, s.c, *(p + 0x6E))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x6C), *(p + 0x6E));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x6C), *(p + 0x6E));
        task_sleep(1);
        fx_timer_tick(p + 0x6C, *(p + 0x6E));
    }
    fx_sounds_stop_mask(u, *(p + 0x6E));
    special_fx_end(*(p + 0x6E));
}
