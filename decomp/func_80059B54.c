/* quad_around_segment - Builds the four corners of a band of given width that follows a line between two points (used for streaks and beams). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

int ratan2_v4();
int rcos_v3();
int rsin();

void quad_around_segment(s16 *out, s16 *p, u16 w)
{
    VECTOR v;
    VECTOR unused[2];
    s32 a;
    s32 nw;

    v.vx = p[3] - p[0];
    v.vy = p[4] - p[1];
    v.vz = p[5] - p[2];
    a = ratan2_v4(-v.vy, v.vx);
    a += 0x400;
    out[0] = p[0] + ((w * rcos_v3(a)) >> 12);
    nw = -w;
    out[1] = p[1] + ((nw * rsin(a)) >> 12);
    out += 4;
    out[0] = p[3] + ((w * rcos_v3(a)) >> 12);
    out[1] = p[4] + ((nw * rsin(a)) >> 12);
    out += 4;
    a += 0x800;
    out[0] = p[3] + ((w * rcos_v3(a)) >> 12);
    out[1] = p[4] + ((nw * rsin(a)) >> 12);
    out += 4;
    out[0] = p[0] + ((w * rcos_v3(a)) >> 12);
    out[1] = p[1] + ((nw * rsin(a)) >> 12);
}
