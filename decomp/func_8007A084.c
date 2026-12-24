/* shot_direction_get - Gives the direction a player shoots: his stick direction (or the computer's aim) turned into a spot in the goal mouth, or the raw direction when asked. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef short s16; typedef int s32;
s16 kick_direction_from_input(s32, u8, s32);
s32 shot_aim_into_goal(u8, s16, s32);
s16 shot_direction_get(s32 arg0, u8 arg1, s32 arg2) {
    s16 r = kick_direction_from_input(arg0, arg1, 0);
    if (arg2 == 0) {
        r = shot_aim_into_goal(arg1, r, 0);
    }
    return r;
}
