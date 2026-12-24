/* special_fx_22_run - Plays the effect of special-move kind 22, the "Charge" tackle of Uruguay, Costa Rica and Argentina: a 3D piece, glowing five-sided rings around the player and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3C6C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_22_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int shotfx_run_streak_draw();
int shotfx_ring_aura_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_22_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C6C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x67C);
        *(p + 0x67A) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x67C);
        *(p + 0x67A) = 2;
    } else {
        *(p + 0x67A) = 100;
    }
    *(p + 0xCA) = arg2;
    *(p + 0x667) = arg2;
    *(p + 0x676) = arg2;
    special_fx_22_setup(p, &s, arg1, *(p + 0x67A));
    while (1) {
        if (s.flags & 1) {
            *(p + 0xCA) = arg2;
            if (shotfx_run_streak_draw(p, s.a, *(p + 0x67A))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            *(p + 0x667) = arg2;
            if (shotfx_ring_aura_draw(p + 0xCC, s.b, *(p + 0x67A))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_rising_model_draw(p + 0x668, s.c, *(p + 0x67A))) {
                s.flags &= 0xFFFB;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x678), *(p + 0x67A));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x678), *(p + 0x67A));
        task_sleep(1);
        fx_timer_tick(p + 0x678, *(p + 0x67A));
    }
    fx_sounds_stop_mask(u, *(p + 0x67A));
    special_fx_end(*(p + 0x67A));
}
