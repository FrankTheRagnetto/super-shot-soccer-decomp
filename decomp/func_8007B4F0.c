/* ball_straight_then_drop_task - The ball's every-frame job for two special kicks: it flies for its planned time, then loses its curve and starts to fall. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x28 - 0x08];
    s32 gravity; s32 unk2C; s32 speed;
    u8 pad34[0x6C - 0x34];
    u16 unk6C;
    u8 pad6E[0x8C - 0x6E];
    s32 unk8C; s32 unk90;
    u8 pad94[0xCC - 0x94];
    s32 unkCC;
    u8 padD0[0x100 - 0xD0];
} Obj;

extern Obj D_800F7D28[24];

void ball_move_frame(void);
int shot_aftertouch_bend(void);

void ball_straight_then_drop_task(void) {
    u16 n;
    s32 i;

    n = D_800F7D28[23].unk6C;
    for (i = 0; i < n; i++) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
    }
    D_800F7D28[23].spin = 0;
    D_800F7D28[23].gravity = 0x2000;
    while (1) {
        ball_move_frame();
        D_800F7D28[23].unkCC++;
    }
}

void ball_curve_until_disturbed_task(void) {
    u16 n;
    s32 s;
    s16 h;
    s32 half;
    s32 t;

    n = D_800F7D28[23].unk6C;
    h = D_800F7D28[23].heading;
    half = D_800F7D28[23].speed / 2;
    while (1) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
        if (h != D_800F7D28[23].heading || D_800F7D28[23].speed < half) {
            D_800F7D28[23].gravity = 0x1000;
        }
        if (D_800F7D28[23].unk6C >= n) {
            break;
        }
        n = D_800F7D28[23].unk6C;
    }
    s = D_800F7D28[23].unk8C + D_800F7D28[23].unk90;
    while (1) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
        if (h != D_800F7D28[23].heading || D_800F7D28[23].speed < half) {
            D_800F7D28[23].gravity = 0x1000;
        }
        t = D_800F7D28[23].unk8C + D_800F7D28[23].unk90;
        if (s != t) {
            s = t;
        }
    }
}
