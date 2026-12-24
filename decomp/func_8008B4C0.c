/* overlay_model_link - Prepares the extra 3D scene model from archive file 0x193 (which must hold exactly 18 parts), hidden until shown. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u32 attribute;
    void *coord2;
    void *tmd;
    u32 id;
    u32 pad;
} GsDOBJ2;

typedef struct {
    u8 data[0x50];
} GsCOORDINATE2;

void GsMapModelingData_v3(u32 *p);
void fatal_error(s32 a, s32 b);
void GsLinkObject5(u32 *tmd, GsDOBJ2 *obj, u32 n);
u32 *GsPresetObject_v5(GsDOBJ2 *obj, u32 *base);

extern u32 *D_80102CB0;
extern u32 D_80102E20;
extern GsDOBJ2 D_80102CB8[];
extern GsCOORDINATE2 D_80102EB8[];
extern u32 D_801034F0[];

void overlay_model_link(void) {
    u32 *p;
    u32 i;
    GsDOBJ2 *obj;
    GsCOORDINATE2 *coord;
    u32 *base;

    p = D_80102CB0;
    p++;
    GsMapModelingData_v3(p);
    p++;
    D_80102E20 = p[0];
    p++;
    if (D_80102E20 != 0x12) {
        fatal_error(0x4B, 0x190);
        D_80102E20 = 0;
    }
    for (i = 0; i < D_80102E20; i++) {
        GsLinkObject5(p, &D_80102CB8[i], i);
    }
    base = D_801034F0;
    obj = D_80102CB8;
    for (i = 0; i < D_80102E20; i++) {
        obj->coord2 = &D_80102EB8[i];
        obj->attribute = 0x80000000;
        base = GsPresetObject_v5(obj, base);
        obj++;
    }
}
