/* pass_target_find - Finds the best team-mate to pass to in the direction a player is facing (within about 45 degrees, not too close, not too far), never the goalkeeper. */
typedef int s32; typedef short s16; typedef unsigned char u8;
void pass_target_scan(u8, s16, s32);
void pass_target_find(s32 arg0, u8 arg1, s16 arg2) {
    if (arg1 < 0xB) {
        pass_target_scan(arg1, arg2, 1);
    } else {
        pass_target_scan(arg1, arg2, 0xC);
    }
}
