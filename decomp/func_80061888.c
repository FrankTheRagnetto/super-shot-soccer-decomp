/* shotfx_particle_spawn_on_edge - Starts one particle of the kind-24 special effect at a random point along the outline of its patch of pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 vx, vy, vz; } VEC;
unsigned short rand16(void);

typedef struct {
    s16 h0;     /* 0x0 */
    u8 b2;      /* 0x2 */
    u8 pad3;
    u8 b4;      /* 0x4 */
    u8 pad5;
    s16 x;      /* 0x6 */
    s16 y;      /* 0x8 */
    s16 z;      /* 0xA */
    u8 bC;      /* 0xC */
} Out;

typedef struct {
    u8 pad[0x1B4];
    VEC p[4];   /* 0x1B4 */
    u16 d[4];   /* 0x1E4 */
    u16 total;  /* 0x1EC */
} Path;

void shotfx_particle_spawn_on_edge(Out *o, Path *s)
{
    u16 t;
    s32 a, b, c;

    o->bC = 1;
    o->b2 = 0;
    o->h0 = 0;
    o->b4 = 0;
    t = rand16() % s->total;
    if (t < s->d[0]) {
        o->x = s->p[0].vx + ((s->p[1].vx - s->p[0].vx) * t) / s->d[0];
        o->y = 0;
        o->z = s->p[0].vz + ((s->p[1].vz - s->p[0].vz) * t) / s->d[0];
    } else if (t < (a = s->d[0] + s->d[1])) {
        t = t - s->d[0];
        o->x = s->p[0].vx + ((s->p[2].vx - s->p[0].vx) * t) / s->d[1];
        o->y = 0;
        o->z = s->p[0].vz + ((s->p[2].vz - s->p[0].vz) * t) / s->d[1];
    } else if (t < (b = a + s->d[2])) {
        t = t - a;
        o->x = s->p[1].vx + ((s->p[3].vx - s->p[1].vx) * t) / s->d[2];
        o->y = 0;
        o->z = s->p[1].vz + ((s->p[3].vz - s->p[1].vz) * t) / s->d[2];
    } else if (t < b + s->d[3]) {
        t = t - b;
        o->x = s->p[2].vx + ((s->p[3].vx - s->p[2].vx) * t) / s->d[3];
        o->y = 0;
        o->z = s->p[2].vz + ((s->p[3].vz - s->p[2].vz) * t) / s->d[3];
    } else {
        o->x = o->y = o->z = 0;
    }
}
