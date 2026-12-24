/* move_to_point_avoid_ball_unused - Unused leftover: would send a player to a spot, pushed away from the ball if too close; nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 ratan2_v4(s32, s32);
s32 rcos_v3(s32);
s32 rsin(s32);
void obj_set_target_on_pitch(s32, s32, s32);
typedef struct { char pad[0x1718]; s32 x; s32 z; } Big;
extern Big D_800F7D28;

void move_to_point_avoid_ball_unused(s32 arg0, s32 arg1, s32 arg2) {
    s32 dx;
    s32 dz;
    s16 ang;

    dx = (D_800F7D28.x - arg1) >> 12;
    dz = (D_800F7D28.z - arg2) >> 12;
    if (dx * dx + dz * dz < 0x2400) {
        ang = ratan2_v4(dx, dz);
        arg1 = D_800F7D28.x + (rsin(ang) << 7);
        arg2 = D_800F7D28.z - (rcos_v3(ang) << 7);
    }
    obj_set_target_on_pitch(arg0, arg1, arg2);
}

s32 obj_pitch_edge_side(s32 *arg0) {
    if (arg0[6] > 0x1B7FFFF) {
        return 1;
    }
    if (arg0[6] < -0x1B80000) {
        return 2;
    }
    if (arg0[7] < -0x11A2000) {
        return 3;
    }
    if (arg0[7] > 0x11A1FFF) {
        return 4;
    }
    return 0;
}
