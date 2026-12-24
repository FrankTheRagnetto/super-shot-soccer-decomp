/* segments_intersect - Tells whether two line segments cross each other. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

s32 segment_crosses_line(s32, s32, s32, s32, s32, s32, s32, s32);

s32 segments_intersect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 a;
    s32 b;

    a = segment_crosses_line(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    b = segment_crosses_line(arg4, arg5, arg6, arg7, arg0, arg1, arg2, arg3);
    if (a == 1 && b == a) {
        return 1;
    }
    return 0;
}
