/* anim_speed_for_frames - Works out how fast to play an animation so that it lasts a wanted number of frames (0x100 = normal speed). */
typedef int s32; typedef unsigned short u16;
s32 func_8001C7B4(u16);
u16 func_8001C7E4(u16 arg0, u16 arg1) {
    return (func_8001C7B4(arg0) << 8) / arg1;
}
