/* team_grid_icon_place - Puts a team badge on the team-select grid at a column and row (three blocks of four columns with a gap between blocks). */
typedef int s32;
void sprite_set_pos(s32, s32, s32);
void team_grid_icon_place(s32 arg0, s32 arg1, s32 arg2) {
    s32 x = arg1 * 0x28 - 0xF8;
    if (arg1 >= 4) {
        x = arg1 * 0x28 - 0xF0;
    }
    if (arg1 >= 8) {
        x += 8;
    }
    sprite_set_pos(arg0, x, arg2 * 0x24 + 0x64);
}
