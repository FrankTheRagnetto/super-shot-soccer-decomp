/* team_grid_cursor_move - Moves a player's cursor on the 12x3 team-select grid, skipping empty squares and the team the other player already chose. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

int menu_cursor_leftright();
int menu_cursor_updown();
int team_grid_index();

void team_grid_cursor_move(u8 arg0, u16 *arg1, u16 *arg2, u8 (*arg3)[12], u16 arg4) {
    u16 r;

    menu_cursor_leftright(arg0, arg1, 12, 1);
    r = team_grid_index(*arg1, *arg2);
    while (arg3[*arg2][*arg1] == 0 || r == arg4) {
        menu_cursor_leftright(arg0, arg1, 12, 0);
        r = team_grid_index(*arg1, *arg2);
    }
    menu_cursor_updown(arg0, arg2, 3, 1);
    r = team_grid_index(*arg1, *arg2);
    while (arg3[*arg2][*arg1] == 0 || r == arg4) {
        menu_cursor_updown(arg0, arg2, 3, 0);
        r = team_grid_index(*arg1, *arg2);
    }
}
