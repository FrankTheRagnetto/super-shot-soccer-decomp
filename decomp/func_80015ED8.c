/* standings_player_row_blink - Makes the player's own line in the group or league table blink (off for half of every 16 frames) and then stay lit from frame 80, so you can spot your team. */
typedef int s32;
void sprite_show(s32);
void sprite_hide(s32);
void standings_player_row_blink(s32 arg0, s32 arg1) {
    if (arg1 >= 8) {
        if (arg1 >= 0x50 || (arg1 &= 0xF) == 0) {
            sprite_show(arg0);
        } else if (arg1 == 8) {
            sprite_hide(arg0);
        }
    }
}
