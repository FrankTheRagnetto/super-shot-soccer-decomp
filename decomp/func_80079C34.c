/* ball_still_task - The ball's every-frame job when it has been placed or dropped: it keeps updating the ball and always marks the ball's own spot as its destination. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u8  pad0E[0x18 - 0x0E];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];
    s16 unk60;
    s16 pad62;
    s16 unk64;
    u8  pad66[0x6C - 0x66];
    u16 unk6C;
    u16 unk6E;
    u8  pad70[0x73 - 0x70];
    u8  unk73;
    u16 unk74;
    u8  pad76[0x80 - 0x76];
    s16 unk80;
    s16 unk82;
    s32 unk84;
    u8  pad88[0x8C - 0x88];
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 target_x;
    s32 target_y;
    u8  padA0[0xB8 - 0xA0];
    s32 unkB8;
    u8  padBC;
    u8  unkBD;
    u8  padBE;
    u8  unkBF;
    u8  shot_power;
    u8  padC1;
    u8  unkC2;
    u8  unkC3[5];
    u8  padC8;
    s8  unkC9;
    u8  formation;
    u8  padCB;
    s32 unkCC;
    u8  unkD0;
    u8  kick;
    u8  unkD2;
    u8  padD3[0xD8 - 0xD3];
    s32 prev_x;
    s32 prev_y;
    s32 prev_z;
    u8  padE4[0x100 - 0xE4];
} Obj;

extern Obj D_800F7D28[24];

void ball_move_frame();
int ball_pass_constants_init();
int shot_aftertouch_bend();

void ball_still_task(void) {
    s32 x;
    s32 y;
    s32 z;

    for (;;) {
        ball_move_frame();
        x = D_800F7D28[23].x;
        y = D_800F7D28[23].y;
        z = D_800F7D28[23].z;
        D_800F7D28[23].unk8C = x;
        D_800F7D28[23].unk90 = y;
        D_800F7D28[23].unk94 = z;
    }
}

void D_80079C6C(void) {
    ball_pass_constants_init();
    for (;;) {
        ball_move_frame();
    }
}

void D_80079C8C(void) {
    u16 s2;
    s32 sum;

    s2 = D_800F7D28[23].unk6C;
    for (;;) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
        if (D_800F7D28[23].gravity == 0) {
            if (D_800F7D28[23].speed <= 0x9FFF || D_800F7D28[23].z > 0x7FFFFD)
                D_800F7D28[23].gravity = 0x1000;
        }
        if (D_800F7D28[23].unk6C < s2) {
            s2 = D_800F7D28[23].unk6C;
            continue;
        }
        break;
    }
    sum = D_800F7D28[23].unk8C + D_800F7D28[23].unk90;
    for (;;) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
        if (D_800F7D28[23].gravity == 0) {
            if (D_800F7D28[23].speed <= 0x9FFF || D_800F7D28[23].z > 0x7FFFFD)
                D_800F7D28[23].gravity = 0x1000;
        }
        if (sum == (D_800F7D28[23].unk8C + D_800F7D28[23].unk90)) {
            continue;
        }
        sum = D_800F7D28[23].unk8C + D_800F7D28[23].unk90;
    }
}

void D_80079DC8(void) {
    for (;;) {
        ball_move_frame();
        shot_aftertouch_bend();
        D_800F7D28[23].unkCC++;
    }
}
