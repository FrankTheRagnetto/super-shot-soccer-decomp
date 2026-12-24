/* camera_update_frame - Each frame moves the camera in the way its current mode says, then waits for the next frame. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

extern u8 D_801028E4;
extern u8 D_801029B4;
extern s32 D_801028B0[];
extern s32 D_801028D8[];
extern s32 D_801028F0[];
extern s32 D_80102920[];
extern s16 D_801029B8[];
extern s16 D_801028CC[];
extern s16 D_801028E8[];
extern s16 D_80102900[];
extern u8 D_80102906;
extern u8 D_801028EE;

void func_80077D68();
void func_80077E8C();
void func_8007801C();
void func_800780F4();
void func_800781C4();
void func_800782E0();
void func_80078808();
void func_80078448();
void func_800149AC();

void func_80077BC0(void) {
    if (D_801028E4 != 2) {
        if (D_801028E4 == 0) {
            if (D_801029B4 == 0) {
                func_80077D68();
            } else {
                func_80077E8C();
            }
        } else if (D_801029B4 == 0) {
            func_8007801C();
        } else {
            func_800780F4();
        }
    } else {
        func_800781C4(&D_801028B0[0], &D_801028D8[0], &D_801028F0[0], &D_80102920[0], 0x80);
        func_800781C4(&D_801028B0[1], &D_801028D8[1], &D_801028F0[1], &D_80102920[1], 0x40);
        func_800781C4(&D_801028B0[2], &D_801028D8[2], &D_801028F0[2], &D_80102920[2], 0x20);
        func_800782E0(&D_801029B8[0], &D_801028CC[0], &D_801028E8[0], &D_80102900[0], 0x80);
        func_800782E0(&D_801029B8[1], &D_801028CC[1], &D_801028E8[1], &D_80102900[1], 0x40);
        func_80078808(D_80102906, D_801028EE);
        func_80078448();
    }
    func_800149AC(1);
}
