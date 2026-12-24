/* keeper_first_reachable_ball_frame - Looks through the ball's forecast for the first moment (from frame 4) when the ball, low enough to catch and inside his own end near the goal, will be within the distance the goalkeeper can run by then. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x; s32 z; s32 t; s32 pad; } Ball16;
typedef struct { u8 pad[0x18]; s32 x; s32 z; u8 pad2[0x54 - 0x20]; s32 r; } Obj;

extern Ball16 D_800F7918[];

int player_attack_dir();

u16 keeper_first_reachable_ball_frame(Obj *arg0, u8 arg1, s32 arg2) {
    u16 i;
    u16 found;
    s32 r;
    s32 x;
    s32 z;
    s32 dx;
    s32 dz;

    found = 0;
    r = arg0->r;
    x = arg0->x;
    z = arg0->z;

    if (player_attack_dir(arg1) == 0) {
        for (i = 4; i < 0x30; i++) {
            if (D_800F7918[i].t < arg2 && D_800F7918[i].x > 0x1103699
                && D_800F7918[i].z > -0xA72B00 && D_800F7918[i].z < 0xA72B00) {
                dx = (x - D_800F7918[i].x) >> 12;
                dz = (z - D_800F7918[i].z) >> 12;
                if ((u32)(dx * dx + dz * dz) < (u32)((r >> 12) * (r >> 12))) {
                    found = i;
                    break;
                }
            }
            r += arg0->r;
        }
    } else {
        for (i = 4; i < 0x30; i++) {
            if (D_800F7918[i].t < arg2 && D_800F7918[i].x < 0x1103699
                && D_800F7918[i].z > -0xA72B00 && D_800F7918[i].z < 0xA72B00) {
                dx = (x - D_800F7918[i].x) >> 12;
                dz = (z - D_800F7918[i].z) >> 12;
                if ((u32)(dx * dx + dz * dz) < (u32)((r >> 12) * (r >> 12))) {
                    found = i;
                    break;
                }
            }
            r += arg0->r;
        }
    }
    return found;
}
