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

void func_80094164();
void func_800149AC();
void func_80014758();
int func_8008A2F4();
void func_8008DFF0();
void func_800762E4();

void func_800890BC(void)
{
    s32 first;
    u8 old;
    u16 sel[4];
    u16 pad;

    func_80094164(1, D_80098A76);
    old = D_801028FC;
    sel[0] = old;
    func_800149AC(1);
    func_80014758(5);
    first = 1;
    while (1) {
        if (func_8008A2F4(D_800FC1D8, sel, 3, 1) == 1 || first == 1) {
            switch (sel[0]) {
            case 0:
                func_80094164(1, D_80098AD8);
                break;
            case 1:
                func_80094164(1, D_80098AE4);
                break;
            case 2:
                func_80094164(1, D_80098AF0);
                break;
            }
            if (first == 0) {
                D_801028FC = sel[0];
            }
            first = 0;
            func_800149AC(4);
        }
        pad = D_800F0FB0[D_800FC1D8];
        if (pad & 0x40) {
            func_8008DFF0(3);
        } else if (pad & 0x10) {
            func_8008DFF0(4);
            D_801028FC = old;
        } else {
            func_800149AC(1);
            continue;
        }
        break;
    }
    if (D_80102974 == 0) {
        func_800762E4(D_801028FC, 0);
    }
    func_80094164(2, D_80098AFC);
    func_80094164(1, D_800989EE);
    func_800149AC(7);
}
