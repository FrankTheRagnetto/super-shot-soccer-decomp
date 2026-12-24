/* special_fx_19_sound - Plays the team sound of special-shot kind 19 for team 1 or 2 each time the special pass is kicked (sound 1 for the first two variants, sound 3 for the third). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
extern u16 D_800D8364;
void team_sfx_play(s32, s32, u16, u16, s32);
void special_fx_19_sound(u8 arg0, u8 arg1) {
    s32 on;
    s32 a = arg0;
    if (arg1 == 1) {
        on = 0;
    } else if (arg1 == 2) {
        on = 1;
    } else {
        return;
    }
    switch (a) { case 0: team_sfx_play(1, on, D_800D8364, D_800D8364, 0); break; case 1: team_sfx_play(1, on, D_800D8364, D_800D8364, 0); break; case 2: team_sfx_play(3, on, D_800D8364, D_800D8364, 0); break; }
}
