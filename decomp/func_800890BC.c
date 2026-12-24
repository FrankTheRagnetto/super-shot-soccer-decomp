/* pause_camera_select_run - Runs the camera choice of the pause menu: the player picks one of three views; Cross keeps it, Triangle goes back to the previous one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_80098A76[];
extern u8 D_80098AD8[];
extern u8 D_80098AE4[];
extern u8 D_80098AF0[];
extern u8 D_80098AFC[];
extern u8 D_800989EE[];
extern u8 D_801028FC;
extern u8 D_800FC1D8;
extern u16 D_800F0FB0[];
extern s8 D_80102974;

void script_channel_start();
void task_sleep();
void task_pause();
int menu_cursor_updown();
void sfx_play();
void camera_mode_set();

void pause_camera_select_run(void)
{
    s32 first;
    u8 old;
    u16 sel[4];
    u16 pad;

    script_channel_start(1, D_80098A76);
    old = D_801028FC;
    sel[0] = old;
    task_sleep(1);
    task_pause(5);
    first = 1;
    while (1) {
        if (menu_cursor_updown(D_800FC1D8, sel, 3, 1) == 1 || first == 1) {
            switch (sel[0]) {
            case 0:
                script_channel_start(1, D_80098AD8);
                break;
            case 1:
                script_channel_start(1, D_80098AE4);
                break;
            case 2:
                script_channel_start(1, D_80098AF0);
                break;
            }
            if (first == 0) {
                D_801028FC = sel[0];
            }
            first = 0;
            task_sleep(4);
        }
        pad = D_800F0FB0[D_800FC1D8];
        if (pad & 0x40) {
            sfx_play(3);
        } else if (pad & 0x10) {
            sfx_play(4);
            D_801028FC = old;
        } else {
            task_sleep(1);
            continue;
        }
        break;
    }
    if (D_80102974 == 0) {
        camera_mode_set(D_801028FC, 0);
    }
    script_channel_start(2, D_80098AFC);
    script_channel_start(1, D_800989EE);
    task_sleep(7);
}
