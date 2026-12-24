/* overlay_light_init - Sets the light for the extra 3D scene: one grey light from the front-top and medium ambient light. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s32 vx, vy, vz;
    u8 r, g, b;
} Light;

extern Light D_800F7CD8;

void GsSetFlatLight_v4(s32, Light *);
void GsSetAmbient(s32, s32, s32);
void GsSetLightMode_v3(s32);

void overlay_light_init(void) {
    D_800F7CD8.vx = -100;
    D_800F7CD8.vy = -100;
    D_800F7CD8.vz = -100;
    D_800F7CD8.r = 0xD0;
    D_800F7CD8.g = 0xD0;
    D_800F7CD8.b = 0xD0;
    GsSetFlatLight_v4(0, &D_800F7CD8);
    GsSetAmbient(0x800, 0x800, 0x800);
    GsSetLightMode_v3(0);
}

