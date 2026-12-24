/* anim_speed_for_frames - Works out how fast to play an animation so that it lasts a wanted number of frames (0x100 = normal speed). */
typedef int s32; typedef unsigned short u16;
s32 anim_length(u16);
u16 anim_speed_for_frames(u16 arg0, u16 arg1) {
    return (anim_length(arg0) << 8) / arg1;
}
