/* ball_path_level_with_keeper - Works out where the ball's flight passes level with the goalkeeper (across the pitch at his own sideways position) and, if that spot is just in front of his goal line, sets it as the spot to get to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);
extern u8 D_800F7D28[];

s32 ball_path_level_with_keeper(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 d;
    s32 c;
    s32 q;
    s32 ax;
    u8 *b;

    b = D_800F7D28;

    d = arg2 - *(s32 *)(b + 0x171C);
    c = fixed_mul(-rcos_v3(*(s16 *)(b + 0x1704)), 0x1000);
    q = (d ^ c) & 0x80000000;
    if (c != 0) {
        if (q) {
            return -1;
        }
        q = ((d / c) < 0) ? -(d / c) : (d / c);
        c = fixed_mul(-rsin(*(s16 *)(b + 0x1704)), 0x1000) * q;
        c += *(s32 *)(b + 0x1718);
        ax = (c < 0) ? -c : c;
        if (ax >= arg3 + 0x01C00000) {
            return -1;
        }
        if (0x01C00000 - arg4 < ax) {
            *(s32 *)(arg0 + 0x8C) = c;
            *(s32 *)(arg0 + 0x90) = arg2;
            return 0;
        }
    }
    return -1;
}
