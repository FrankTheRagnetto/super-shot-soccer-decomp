/* special_fx_12_setup - Prepares the pieces of the on-screen effect of special-shot kind 12 (shots 0x24-0x26, owned by teams 13 and 32) for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
void shotfx_run_band_init(s32 *, u16, u8, u8);
void shotfx_spark_stream_init(s32 *, u16, u8, u8);
void shotfx_ground_ring_init(s32 *, u16, u8, u8);

void special_fx_12_setup(s32 *p, u8 *q, u16 a, u8 b)
{
    *(u16 *)(p + 0x37C) = a;
    p[0] = 0x1F800000;
    p[1] = 0x1F800020;
    p[2] = 0x1F800060;
    p[3] = 0x1F800070;
    p[4] = 0x1F800078;
    p[0x18A] = 0x1F800084;
    p[0x18B] = 0x1F8000A8;
    p[0x18C] = 0x1F8000C8;
    p[0x18D] = 0x1F8000E8;
    p[0x18E] = 0x1F800108;
    p[0x18F] = 0x1F800128;
    p[0x190] = 0x1F800148;
    p[0x191] = 0x1F800168;
    p[0x192] = 0x1F800178;
    p[0x234] = 0x1F800184;
    p[0x235] = 0x1F8001A4;
    shotfx_run_band_init(p, *(u16 *)(p + 0x37C), q[2], b);
    shotfx_spark_stream_init(p + 0x18A, *(u16 *)(p + 0x37C), q[3], b);
    shotfx_ground_ring_init(p + 0x234, *(u16 *)(p + 0x37C), q[4], b);
}
