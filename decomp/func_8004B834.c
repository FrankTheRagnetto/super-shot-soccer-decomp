/* angle_from_attacked_goal - Gives the direction from the goal a player's team is attacking to an object, so moves and shots can be aimed at that goal. */
typedef int s32; typedef short s16; typedef unsigned char u8;
typedef struct { char pad[0x18]; s32 x; s32 z; } S;
s32 player_attack_dir(u8);
s32 ratan2_v4(s32, s32);
s16 angle_from_attacked_goal(S *arg0, u8 arg1) {
    s32 x;
    if (player_attack_dir(arg1) == 0) {
        x = arg0->x + 0x1C00000;
    } else {
        x = arg0->x - 0x1C00000;
    }
    return ratan2_v4(x, arg0->z);
}
