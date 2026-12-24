/* special_fx_13_play - Plays the on-screen effect of special-shot kind 13 (the aura that knocks down opponents in front) for the team that used it, frame by frame until all its pieces and its sounds are done; kind 13 belongs to teams 18 (record 6), 19 and 26, slot 1 (shots 0x27-0x29). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;

extern S4 D_800D3BE8[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
int task_sleep();
int special_fx_end();
int special_fx_13_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_ground_ring_draw();
int shotfx_ring_aura_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int memset();

void special_fx_13_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    u8 *p;
    s32 u;
    s32 r;

    s = D_800D3BE8[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = D_800FC420;
        memset(p, 0, 0xAC0);
        *((u8 *)p + 0xABE) = 1;
    } else if (D_800F9594 == 11) {
        p = D_800FF630;
        memset(p, 0, 0xAC0);
        *((u8 *)p + 0xABE) = 2;
    } else {
        *((u8 *)p + 0xABE) = 100;
    }
    *((u8 *)p + 0x51E) = arg2;
    *((u8 *)p + 0xABB) = arg2;
    special_fx_13_setup(p, &s, arg1, *((u8 *)p + 0xABE));
    while (1) {
        if (s.flags & 1) {
            if (shotfx_ground_ring_draw(p, s.a, *((u8 *)p + 0xABE))) {
                s.flags &= 0xFFFE;
            }
        }
        if (s.flags & 2) {
            if (shotfx_ring_aura_draw((u8 *)p + 0x520, s.b, *((u8 *)p + 0xABE))) {
                s.flags &= 0xFFFD;
            }
        }
        r = fx_sound_script_step(arg0, u, &t, *(u16 *)((u8 *)p + 0xABC), *((u8 *)p + 0xABE));
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(*(u16 *)((u8 *)p + 0xABC), *((u8 *)p + 0xABE));
        task_sleep(1);
        fx_timer_tick((u8 *)p + 0xABC, *((u8 *)p + 0xABE));
    }
    fx_sounds_stop_mask(u, *((u8 *)p + 0xABE));
    special_fx_end(*((u8 *)p + 0xABE));
}
