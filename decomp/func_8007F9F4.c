/* ball_in_net_step - Moves the ball through a goal one frame: the net bulges and slows it to a stop, pushes it back out, lets it fall, and then goes back to rest. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x18 - 0x08];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;
typedef struct { u8 unk00; u8 state; u8 pad02[0x70 - 0x02]; s32 timer; } St;
extern Obj D_800F7D28[];
extern St D_801029E0;
#define ABS(x) ((x) < 0 ? -(x) : (x))
void ball_keep_inside_net();
void goal_net_bend();
int div_or_zero();
void ball_mirror_heading_back();
int SquareRoot0_v3();
void goal_net_reset();

void ball_in_net_step(void) {
    s32 t;

    ball_keep_inside_net();
    if (D_800F7D28[23].x < 0) {
        goal_net_bend(D_800F7D28[23].x - 0x369D0, D_800F7D28[23].y, D_800F7D28[23].z + 0xF);
    } else {
        goal_net_bend(D_800F7D28[23].x + 0x369D0, D_800F7D28[23].y, D_800F7D28[23].z + 0xF);
    }
    switch (D_801029E0.state) {
    case 0:
        D_800F7D28[23].accel = -div_or_zero(D_800F7D28[23].speed, 3);
        D_800F7D28[23].vz = 0;
        D_800F7D28[23].gravity = 0x1000;
        D_801029E0.state++;
        break;
    case 1:
        if (D_800F7D28[23].speed == 0) {
            D_801029E0.state++;
        }
        break;
    case 2:
        ball_mirror_heading_back();
        t = (ABS(D_800F7D28[23].x) - 0x1CF5C21) >> 1;
        if (t < 0) {
            t = 0;
        }
        D_800F7D28[23].accel = 0x1000;
        D_801029E0.timer = SquareRoot0_v3(div_or_zero(t, 0x1000) << 1);
        if (D_801029E0.timer == 0) {
            D_801029E0.timer = 1;
        }
        D_801029E0.state++;
        break;
    case 3:
        if (--D_801029E0.timer == -1) {
            D_800F7D28[23].accel = 0;
            D_801029E0.state++;
        }
        break;
    case 4:
        D_800F7D28[23].gravity = 0x2000;
        D_801029E0.state++;
        break;
    case 5:
        D_800F7D28[23].accel = 0;
        if (ABS(D_800F7D28[23].x) <= 0x1CF5C11) {
            D_801029E0.state++;
        }
        break;
    case 6:
        D_800F7D28[23].accel = 0;
        goal_net_reset();
        break;
    }
    if (ABS(D_800F7D28[23].x) > 0x1E8F5BA) {
        if (D_800F7D28[23].x > 0) {
            D_800F7D28[23].x = 0x1E8F5BA;
        } else {
            D_800F7D28[23].x = -0x1E8F5BA;
        }
    }
}
