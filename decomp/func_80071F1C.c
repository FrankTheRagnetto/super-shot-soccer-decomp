/* fx_sounds_stop_mask - Stops the special-shot sounds that the effect's sound list started (one bit per voice), for the team that fired. */
typedef unsigned char u8; typedef int s32;
void team_sfx_stop(s32, s32);
void fx_sounds_stop_mask(s32 arg0, u8 arg1) {
    s32 on, i, bit;
    if (arg1 == 1) {
        on = 0;
    } else if (arg1 == 2) {
        on = 1;
    } else {
        return;
    }
    for (i = 0, bit = 1; i < 0x20; i++, bit <<= 1) {
        if (arg0 & bit) {
            team_sfx_stop(i, on);
        }
    }
}
