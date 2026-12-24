/* quad_across_segment_end - Builds the four corners of a band across the end of a line, between two distances from it. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 x, y; s16 pad[2]; } Pt8;

int ratan2_v4();
int rcos_v3();
int rsin();

void quad_across_segment_end(Pt8 *arg0, s16 *arg1, u16 arg2, u16 arg3) {
    VECTOR v;
    MATRIX m;
    s32 a;

    v.vx = arg1[3] - arg1[0];
    v.vy = arg1[4] - arg1[1];
    v.vz = arg1[5] - arg1[2];
    a = ratan2_v4(-v.vy, v.vx);
    a += 0x400;
    arg0->x = arg1[3] + ((arg2 * rcos_v3(a)) >> 12);
    arg0->y = arg1[4] + ((-arg2 * rsin(a)) >> 12);
    arg0++;
    arg0->x = arg1[3] + ((arg3 * rcos_v3(a)) >> 12);
    arg0->y = arg1[4] + ((-arg3 * rsin(a)) >> 12);
    arg0++;
    a += 0x800;
    arg0->x = arg1[3] + ((arg2 * rcos_v3(a)) >> 12);
    arg0->y = arg1[4] + ((-arg2 * rsin(a)) >> 12);
    arg0++;
    arg0->x = arg1[3] + ((arg3 * rcos_v3(a)) >> 12);
    arg0->y = arg1[4] + ((-arg3 * rsin(a)) >> 12);
}
