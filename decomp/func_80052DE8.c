/* special_fx_05_play - Plays the on-screen effect of special-shot kind 5 for the team that used it, frame by frame until all its pieces and its sounds are done; kind 5 belongs to teams 3, 7 and 13, in slot 0 and slot 3 (shots 0x0F-0x11). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u16 flags; u8 a; u8 b; } S4;
typedef struct {
    u8 pad0[0x2A6];
    u8 u2A6;
    u8 pad2A7;
    u8 sub2A8[0x7C6 - 0x2A8];
    u8 u7C6;
    u8 pad7C7;
    u16 u7C8;
    u8 u7CA;
    u8 pad7CB;
} Team;

extern S4 D_800D3B5C[];
extern u16 D_800F9594;
extern Team D_800FC420;
extern Team D_800FF630;
int memset();
int special_fx_05_setup();
int shotfx_spark_stream_draw();
int shotfx_ground_ring_draw();
int fx_sound_script_step();
int special_fx_frame_set();
int task_sleep();
int fx_timer_tick();
int fx_sounds_stop_mask();
int special_fx_end();

void special_fx_05_play(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    S4 s;
    s16 t;
    Team *p;
    s32 u;
    s32 r;

    s = D_800D3B5C[arg3];
    t = 0;
    if (D_800F9594 == 10) {
        p = &D_800FC420;
        memset(p, 0, 0x7CC);
        p->u7CA = 1;
    } else if (D_800F9594 == 11) {
        p = &D_800FF630;
        memset(p, 0, 0x7CC);
        p->u7CA = 2;
    } else {
        p->u7CA = 100;
    }
    p->u2A6 = arg2;
    p->u7C6 = arg2;
    special_fx_05_setup(p, &s, arg1, p->u7CA);
    while (1) {
        if ((s.flags & 1) && shotfx_spark_stream_draw(p, s.a, p->u7CA)) {
            s.flags &= 0xFFFE;
        }
        if ((s.flags & 2) && shotfx_ground_ring_draw(p->sub2A8, s.b, p->u7CA)) {
            s.flags &= 0xFFFD;
        }
        r = fx_sound_script_step(arg0, u, &t, p->u7C8, p->u7CA);
        if (s.flags == 0 && (r & 1)) {
            break;
        }
        special_fx_frame_set(p->u7C8, p->u7CA);
        task_sleep(1);
        fx_timer_tick(&p->u7C8, p->u7CA);
    }
    fx_sounds_stop_mask(u, p->u7CA);
    special_fx_end(p->u7CA);
}
