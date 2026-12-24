/* tackle_foul_roll - After a tackle hits an opponent, rolls the dice for a foul, and if it is one whether it is a plain foul, a yellow card or a sending-off; the odds depend on the kind of tackle and the angle, and the special tackles are never punished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0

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

typedef struct { s32 x; s32 y; } Vec2;

extern Obj D_800F7D28[24];
extern s8  D_800FB585;
extern u8  D_800F7D10;
extern Vec2 D_800F9548;
extern u8  D_800D1E54[];
extern u8  D_800D1E6C[];
extern u8  D_800D1E84[];

extern s32 special_shot_family_get();
extern s32 rand_byte();
extern s32 angle_diff();
void match_event_push();

s32 tackle_foul_roll(Obj *arg0, u8 arg1, u16 arg2) {
    s32 ret = 0;
    u8 *t;
    u32 r;
    u32 k;

    if ((u16)(special_shot_family_get(arg1) - 0x15) < 2) {
        goto end;
    }
    if (D_800FB585 != 1) {
        goto end;
    }
    if (arg1 < 0xB) {
        if (arg2 < 0xB) {
            return 0;
        }
    } else {
        if (arg2 >= 0xB) {
            return 0;
        }
    }
    switch (arg0->unk6E & 0xFFFE) {
    case 0xDE:
        t = D_800D1E54;
        break;
    case 0xE0:
        t = D_800D1E6C;
        break;
    case 0xE2:
        t = D_800D1E84;
        break;
    }
    r = rand_byte();
    k = angle_diff(arg0->spin, (s16)(D_800F7D28[arg2].spin + 0x800)) & 0x7FF;
    k >>= 8;
    t += k * 3;
    if (r < t[0]) {
        ret = 1;
        D_800F7D10 = 1;
        match_event_push(0xB, arg1, (u8)arg2);
        D_800F9548.x = D_800F7D28[arg2].x;
        D_800F9548.y = D_800F7D28[arg2].y;
        r = rand_byte();
        if (r < t[1]) {
            D_800F7D10 = 2;
        } else {
            r = (u8)(r - t[1]);
            if (r < t[2]) {
                D_800F7D10 = 3;
            }
        }
    }
end:
    return ret;
}
