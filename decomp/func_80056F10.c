/* special_fx_24_run - Plays the on-screen effect of special-move kind 24 (the "wall" defence of Denmark, South Africa and China, probably "Viking Ship" / "Golden Wall" / "Great Wall"): a 3D shape at the aimed spot, a cloud of particles and a rising 3D shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } S4;

extern S4 D_800D3C8C[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_24_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int shotfx_target_model_draw();
int shotfx_particles_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_24_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3C8C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x224);
        *(p + 0x222) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x224);
        *(p + 0x222) = 2;
    } else {
        *(p + 0x222) = 100;
    }
    special_fx_24_setup(p, &s, arg1, *(p + 0x222));
    while (1) {
        if (s.flags & 4) {
            *(p + 0xE) = arg2;
            if (shotfx_rising_model_draw(p, s.c, *(p + 0x222))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 1) {
            if (shotfx_target_model_draw(p + 0x10, s.a, *(p + 0x222))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_particles_draw(p + 0x2C, s.b, *(p + 0x222))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x220), *(p + 0x222));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x220), *(p + 0x222));
        task_sleep(1);
        fx_timer_tick(p + 0x220, *(p + 0x222));
    }
    fx_sounds_stop_mask(u, *(p + 0x222));
    special_fx_end(*(p + 0x222));
}
