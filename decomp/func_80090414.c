/* team_select_both - The team choice screen for friendlies: both teams are picked on the 3x12 grid, one after the other with one controller or at the same time by two players, and the same team cannot be taken twice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800E9664;
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u16 D_800F0FB0[2];
extern u8 D_8010C546[];
extern u8 D_8009CCF8[];
extern u8 D_8009F68A[];
void script_start(void *, int);
void script_channel_start(int, void *);
void task_sleep(int);
void sprite_hide(int);
void sprite_show(int);
u16 team_grid_cursor_move(int, u16 *, u16 *, u8 (*)[12], int);
void team_grid_icon_place(int, int, int);
void team_preview_left_show(int);
void team_preview_right_show(int);
void sfx_play(int);

s32 team_select_both(void)
{
    s32 done[2];
    u8 grid[3][12];
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    s32 i;
    s32 j;
    s32 prev;
    s32 prev2;
    s32 sel;
    s32 ret;

    script_start(D_8009CCF8, 1);
    for (i = 0; i < 3; i++) {
        for (j = 11; j >= 0; j--) {
            grid[i][j] = 1;
        }
    }
    task_sleep(0x1F);
    for (i = 0; i < 3; i++) {
        if ((grid[2][i + 8] = D_8010C546[i]) == 1) {
            sprite_show(i + 0xA0);
        }
    }
    grid[2][11] = 0;
    task_sleep(0x32);
    prev2 = -1;
    prev = -1;
    D_800E971C = 0;
    d = 0;
    b = 0;
    a = 0;
    if (D_800E9664 != 3) {
        sel = 0x49;
        if (D_800E9664 == 1) {
            sel = 0x47;
        }
        sprite_show(sel);
        while (1) {
            D_800E971C = team_grid_cursor_move(0, &a, &b, grid, 99);
            team_grid_icon_place(sel, a, b);
            if (prev != D_800E971C) {
                prev = D_800E971C;
                team_preview_left_show(prev);
                task_sleep(1);
            }
            if (D_800F0FB0[0] & 0x40) {
                sfx_play(3);
                task_sleep(1);
                sprite_show(0x4A);
                if (D_800E971C != 0) {
                    c = 0;
                } else {
                    c = 1;
                }
                d = 0;
                ret = 0;
                while (1) {
                    D_800E971E = team_grid_cursor_move(0, &c, &d, grid, D_800E971C);
                    team_grid_icon_place(0x4A, c, d);
                    if (prev2 != D_800E971E) {
                        prev2 = D_800E971E;
                        team_preview_right_show(prev2);
                        task_sleep(1);
                    }
                    if (D_800F0FB0[0] & 0x40) {
                        sfx_play(3);
                        task_sleep(8);
                        break;
                    }
                    if (D_800F0FB0[0] & 0x10) {
                        script_channel_start(2, D_8009F68A);
                        sfx_play(4);
                        task_sleep(1);
                        sprite_hide(0x4A);
                        prev2 = -1;
                        ret = -1;
                        break;
                    }
                    task_sleep(1);
                }
                if (ret == 0) {
                    break;
                }
            }
            if (D_800F0FB0[0] & 0x10) {
                sfx_play(4);
                ret = -1;
                break;
            }
            task_sleep(1);
        }
    } else {
        c = 0xB;
        D_800E971E = 0x1B;
        sprite_show(0x47);
        sprite_show(0x48);
        team_grid_icon_place(0x47, a, b);
        ret = 0;
        team_grid_icon_place(0x48, c, d);
        done[1] = 0;
        done[0] = 0;
        while (done[0] == 0 || done[1] == 0) {
            if (done[0] == 0) {
                D_800E971C = team_grid_cursor_move(0, &a, &b, grid, D_800E971E);
                team_grid_icon_place(0x47, a, b);
                if (prev != D_800E971C) {
                    prev = D_800E971C;
                    team_preview_left_show(prev);
                    task_sleep(1);
                }
                if (D_800F0FB0[0] & 0x40) {
                    sfx_play(3);
                    done[0] = 1;
                }
                if (D_800F0FB0[0] & 0x10) {
                    sfx_play(4);
                    ret = -1;
                    break;
                }
            } else if (D_800F0FB0[0] & 0x10) {
                sfx_play(4);
                done[0] = 0;
            }
            if (done[1] == 0) {
                D_800E971E = team_grid_cursor_move(1, &c, &d, grid, D_800E971C);
                team_grid_icon_place(0x48, c, d);
                if (prev2 != D_800E971E) {
                    prev2 = D_800E971E;
                    team_preview_right_show(prev2);
                    task_sleep(1);
                }
                if (D_800F0FB0[1] & 0x40) {
                    sfx_play(3);
                    done[1] = 1;
                }
                if (D_800F0FB0[1] & 0x10) {
                    sfx_play(4);
                    ret = -1;
                    break;
                }
            } else if (D_800F0FB0[1] & 0x10) {
                sfx_play(4);
                done[1] = 0;
            }
            task_sleep(1);
        }
        task_sleep(8);
    }
    return ret;
}
