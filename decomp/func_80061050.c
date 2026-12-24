/* shotfx_sparkcloud_spawn - Starts one sparkle of the cloud around the ball at a random spot near it, with its starting brightness and speed. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 v[3]; s16 x6; s16 x8; u8 xA; u8 xB; u8 xC; } S;
u16 func_80075088(void);
void func_80061050(S *arg0, s16 *arg1) {
    s32 i;
    s16 t;
    arg0->xA = 0x80;
    arg0->xC = 0xF;
    arg0->xB = 1;
    arg0->x8 = 0;
    arg0->x6 = 0x400;
    for (i = 0; i < 3; i++) {
        t = func_80075088() % 200;
        t -= 100;
        arg0->v[i] = t + arg1[i];
    }
}
