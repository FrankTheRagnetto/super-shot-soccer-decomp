/* ball_bounce_ground - When the ball hits the ground, makes it bounce up lower and slower, or just roll if it barely dropped, and works out where it will land next. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x18 - 0x08];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x6C - 0x38];
    u16 unk6C;
    u8 pad6E[0x8C - 0x6E];
    s32 unk8C; s32 unk90;
    u8 pad94[0xD2 - 0x94];
    u8 unkD2;
    u8 padD3[0x100 - 0xD3];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_800D146C[];

int special_shot_on_bounce();
int fixed_mul(int, int);
int div_or_zero(int, int);
int rsin(int);
int rcos_v3(int);

#define B D_800F7D28[23]

void ball_bounce_ground(void) {
    int m;
    int t;
    int k;

    if (B.vz < -0x3000) {
        if (special_shot_on_bounce() == 0) {
            B.vz = -fixed_mul(B.vz, 0x947);
            if (B.vz < 0x3000) {
                B.vz = 0;
            }
            k = 0xC00;
        } else {
            B.vz = -B.vz;
            if (B.unkD2 != 0) {
                k = D_800D146C[B.unkD2];
            } else {
                k = 0xC00;
            }
        }
        B.speed = fixed_mul(B.speed, k);
        if (B.unk6C != 0) {
            return;
        }
        B.unk6C = div_or_zero(B.vz, B.gravity) << 1;
        if (B.accel == 0) {
            m = B.speed * B.unk6C;
        } else {
            t = div_or_zero(B.speed, B.accel);
            if (t < B.unk6C) {
                int s = B.speed; m = (B.accel + s) * t;
            } else {
                int s = B.speed; m = (B.accel + s) * B.unk6C;
            }
        }
        B.unk8C = B.x - fixed_mul(rsin(B.heading), m);
        B.unk90 = B.y - fixed_mul(rcos_v3(B.heading), m);
    } else {
        B.vz = 0;
        if (B.accel == 0) {
            B.speed = fixed_mul(B.speed, 0xF85);
        }
        B.unk8C = B.x;
        B.unk90 = B.y;
    }
}
