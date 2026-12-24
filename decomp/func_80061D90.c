/* fx_quad_edge_lengths - Measures the four sides of a flat four-cornered effect shape lying on the pitch, and their total, so the special-shot effect of kind 24 can stretch its pictures along the edges. (name and description are a best reading, not yet confirmed) */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { s32 x, y, z; } Pt;
typedef struct {
    u8 pad[0x1B4];
    Pt p[4];
    s16 len[4];
    s16 total;
} Shape;

extern s32 SquareRoot0_v3(s32);

void fx_quad_edge_lengths(Shape *s)
{
    s32 d[4][2];
    s32 pad[2];

    d[0][0] = s->p[0].x - s->p[1].x;
    d[0][1] = s->p[0].z - s->p[1].z;
    d[1][0] = s->p[0].x - s->p[2].x;
    d[1][1] = s->p[0].z - s->p[2].z;
    d[2][0] = s->p[1].x - s->p[3].x;
    d[2][1] = s->p[1].z - s->p[3].z;
    d[3][0] = s->p[2].x - s->p[3].x;
    d[3][1] = s->p[2].z - s->p[3].z;
    s->len[0] = SquareRoot0_v3(d[0][0] * d[0][0] + d[0][1] * d[0][1]);
    s->len[1] = SquareRoot0_v3(d[1][0] * d[1][0] + d[1][1] * d[1][1]);
    s->len[2] = SquareRoot0_v3(d[2][0] * d[2][0] + d[2][1] * d[2][1]);
    s->len[3] = SquareRoot0_v3(d[3][0] * d[3][0] + d[3][1] * d[3][1]);
    s->total = s->len[0] + s->len[1] + s->len[2] + s->len[3];
}
