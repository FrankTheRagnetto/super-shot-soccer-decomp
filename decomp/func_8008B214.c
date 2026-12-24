/* goal_scene_light_dim_unused - Unused: would dim the goal-scene light on a 0-31 scale (0 = normal brightness); nothing in the game calls it. */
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

void goal_scene_light_dim_unused(s32 arg0) {
    s32 t;
    s32 a;
    s32 c;

    t = 0x1F - arg0;
    c = (t * 1718) >> 8;
    a = (t * 16912) >> 8;
    D_800F7CD8.r = c;
    D_800F7CD8.g = c;
    D_800F7CD8.b = c;
    GsSetFlatLight_v4(0, &D_800F7CD8);
    GsSetAmbient(a, a, a);
    GsSetLightMode_v3(0);
}
