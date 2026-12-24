/* fx_ribbon_edge_points - Works out the two edge points of a ribbon at one bend (from three points in a row and a width), so a special-shot trail can be drawn as a smooth band behind the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y, z; } P3;
int ratan2_v4();
int rcos_v3();
int rsin();

void fx_ribbon_edge_points(SVECTOR *out, P3 *p, u16 w) {
    VECTOR d1;
    VECTOR d2;
    VECTOR a;
    s32 side;

    d1.vx = p[1].x - p[0].x;
    d1.vy = p[1].y - p[0].y;
    d2.vx = p[2].x - p[1].x;
    d2.vy = p[2].y - p[1].y;
    a.vx = ratan2_v4(d1.vy, d1.vx);
    side = 0;
    a.vy = ratan2_v4(d2.vy, d2.vx);
    if (a.vy < a.vx) {
        side = a.vx < a.vy + 0x800;
    } else if (a.vy < a.vx + 0x800) {
        side = 1;
    }
    if (side) {
        a.vz = ((a.vx + a.vy) >> 1) + 0x400;
    } else {
        a.vz = ((a.vx + a.vy) >> 1) - 0x400;
    }
    out->vx = p[1].x + ((rcos_v3(a.vz) * w) >> 12);
    out->vy = p[1].y + ((rsin(a.vz) * w) >> 12);
    out++;
    if (side) {
        a.vz = ((a.vx + a.vy) >> 1) - 0x400;
    } else {
        a.vz = ((a.vx + a.vy) >> 1) + 0x400;
    }
    out->vx = p[1].x + ((rcos_v3(a.vz) * w) >> 12);
    out->vy = p[1].y + ((rsin(a.vz) * w) >> 12);
}
