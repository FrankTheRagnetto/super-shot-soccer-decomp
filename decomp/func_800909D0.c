/* team_grid_cursor_move - Moves a player's cursor on the 12x3 team-select grid, skipping empty squares and the team the other player already chose. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

int func_8008A430();
int func_8008A2F4();
int func_800909A4();

void func_800909D0(u8 arg0, u16 *arg1, u16 *arg2, u8 (*arg3)[12], u16 arg4) {
    u16 r;

    func_8008A430(arg0, arg1, 12, 1);
    r = func_800909A4(*arg1, *arg2);
    while (arg3[*arg2][*arg1] == 0 || r == arg4) {
        func_8008A430(arg0, arg1, 12, 0);
        r = func_800909A4(*arg1, *arg2);
    }
    func_8008A2F4(arg0, arg2, 3, 1);
    r = func_800909A4(*arg1, *arg2);
    while (arg3[*arg2][*arg1] == 0 || r == arg4) {
        func_8008A2F4(arg0, arg2, 3, 0);
        r = func_800909A4(*arg1, *arg2);
    }
}
