/* special_fx_23_run - Plays the on-screen effect of special-move kind 23 (a no-ball move of Turkey and USA, probably "Trojan Horse" / "Freedom Goddess"): a rising 3D shape plus a turning 3D piece. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3C80[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_23_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int shotfx_grow_spin_model_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_23_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C80[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x4C);
        *((u8 *)p + 0x4A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x4C);
        *((u8 *)p + 0x4A) = 2;
    } else {
        *((u8 *)p + 0x4A) = 100;
    }
    *((u8 *)p + 0xE) = arg2;
    special_fx_23_setup(p, &s, arg1, *((u8 *)p + 0x4A));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_rising_model_draw(p, s.a, *((u8 *)p + 0x4A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *((u8 *)p + 0x46) = arg2;
            if (shotfx_grow_spin_model_draw((u8 *)p + 0x10, s.b, *((u8 *)p + 0x4A))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x48), *((u8 *)p + 0x4A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x48), *((u8 *)p + 0x4A));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x48, *((u8 *)p + 0x4A));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x4A));
    special_fx_end(*((u8 *)p + 0x4A));
}
