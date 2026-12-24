/* special_fx_27_run - Plays the effect of special-move kind 27, the "Tower" move of France, Nigeria and England: six 3D pieces built on the player's spot, ending with a rising shape. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } S8;

extern S8 D_800D3CB8[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_27_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
int fx27_lightning_draw();
int fx27_ray_cone_draw();
int fx27_column_draw();
int fx_model_grow_stretch_draw();
int fx27_stunned_sparks_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_27_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S8 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CB8[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x10E8);
        *((u8 *)p + 0x10E6) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x10E8);
        *((u8 *)p + 0x10E6) = 2;
    } else {
        *((u8 *)p + 0x10E6) = 100;
    }
    *((u8 *)p + 0xCB) = arg2;
    *((u8 *)p + 0xE1E) = arg2;
    *((u8 *)p + 0xFFE) = arg2;
    *((u8 *)p + 0x103E) = arg2;
    *((u8 *)p + 0x10D2) = arg2;
    *((u8 *)p + 0x10E2) = arg2;
    special_fx_27_setup(p, &s, arg1, *((u8 *)p + 0x10E6));
    while (1) {
        if (s.flags & 1) {
            if (fx27_lightning_draw(p, s.a, *((u8 *)p + 0x10E6))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (fx27_ray_cone_draw((u8 *)p + 0xCC, s.b, *((u8 *)p + 0x10E6))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (fx27_column_draw((u8 *)p + 0xE20, s.c, *((u8 *)p + 0x10E6))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (fx_model_grow_stretch_draw((u8 *)p + 0x1000, s.d, *((u8 *)p + 0x10E6))) {
                s.flags &= 0xFFF7;
            }
        }
        if (fx27_stunned_sparks_draw((u8 *)p + 0x1040, s.e, *((u8 *)p + 0x10E6))) {
            s.flags &= 0xFFEF;
        } else {
            s.flags |= 0x10;
        }
        if (s.flags & 32) {
            if (shotfx_rising_model_draw((u8 *)p + 0x10D4, s.f, *((u8 *)p + 0x10E6))) {
                s.flags &= 0xFFDF;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0x10E4), *((u8 *)p + 0x10E6));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0x10E4), *((u8 *)p + 0x10E6));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0x10E4, *((u8 *)p + 0x10E6));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0x10E6));
    special_fx_end(*((u8 *)p + 0x10E6));
}
