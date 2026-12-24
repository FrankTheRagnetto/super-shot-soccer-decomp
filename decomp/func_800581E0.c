/* special_fx_29_run - Plays the effect of goalkeeper special kind 29 (Paraguay's and the Netherlands' keeper move, probably "Charisma Punch" / "Orange Smash"): a spinning flash on the ball, sprites and two more 3D pieces. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; u8 c; u8 d; } SE;

extern SE D_800D3CE8[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_29_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ball_flash_draw();
int shotfx_ball_light_rays_draw();
int fx_side_pieces_park();
int fx_anchor_point_update();
int fx29_keeper_model_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_29_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    SE s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3CE8[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0x494);
        *(p + 0x492) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0x494);
        *(p + 0x492) = 2;
    } else {
        *(p + 0x492) = 100;
    }
    *(p + 0x48) = arg2;
    *(p + 0x79) = arg2;
    *(p + 0x46E) = arg2;
    *(p + 0x48F) = arg2;
    special_fx_29_setup(p, &s, arg1, *(p + 0x492));
    while (1) {
        fx_anchor_point_update(p, s.a, *(p + 0x492));
        if (s.flags & 2) {
            if (shotfx_ball_flash_draw(p + 0x4C, s.b, *(p + 0x492))) {
                s.flags &= 0xFFFD;
            }
        }
        if (s.flags & 4) {
            if (shotfx_ball_light_rays_draw(p + 0x7C, s.c, *(p + 0x492))) {
                s.flags &= 0xFFFB;
            }
        }
        if (s.flags & 8) {
            if (fx29_keeper_model_draw(p + 0x470, s.d, *(p + 0x492))) {
                s.flags &= 0xFFF7;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)(p + 0x490), *(p + 0x492));
        if (s.flags == 0 && (r & 1)) {
            fx_side_pieces_park();
            break;
        }
        special_fx_frame_set(*(u16 *)(p + 0x490), *(p + 0x492));
        task_sleep(1);
        fx_timer_tick(p + 0x490, *(p + 0x492));
    }
    fx_sounds_stop_mask(u, *(p + 0x492));
    special_fx_end(*(p + 0x492));
}
