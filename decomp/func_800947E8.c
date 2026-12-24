/* color_to_vector - Turns a red/green/blue colour into a fixed-point number triple (x4096). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;

typedef struct { s32 vx, vy, vz; } VECTOR;
typedef struct { u8 r, g, b, cd; } CVECTOR;

void color_to_vector(VECTOR *v, CVECTOR *c) {
    v->vx = c->r << 12;
    v->vy = (*(u16 *)c & 0xFF00) << 4;
    v->vz = c->b << 12;
}
