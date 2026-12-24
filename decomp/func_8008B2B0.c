/* goal_scene_coords_init - Sets the starting positions of the goal-celebration effect's 18 pieces: 16 flying pieces in front of the camera and two side pieces lower down. */
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    SVECTOR *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;

extern GsCOORDINATE2 D_80102E40;
extern SVECTOR D_80102E90;
extern GsCOORDINATE2 D_80102EB8[18];
extern SVECTOR D_80103458[18];

void GsInitCoordinate2_v3(GsCOORDINATE2 *, GsCOORDINATE2 *);

void goal_scene_coords_init(void)
{
    s16 i;

    GsInitCoordinate2_v3(0, &D_80102E40);
    D_80102E90.vz = 0;
    D_80102E90.vy = 0;
    D_80102E90.vx = 0;
    D_80102E40.coord.t[0] = 0;
    D_80102E40.coord.t[1] = 0;
    D_80102E40.coord.t[2] = -0xFA0;
    for (i = 0; i < 16; i++) {
        GsInitCoordinate2_v3(&D_80102E40, &D_80102EB8[i]);
        D_80103458[i].vx = 0;
        D_80103458[i].vy = 0x800;
        D_80103458[i].vz = 0;
        D_80102EB8[i].coord.t[0] = 0;
        D_80102EB8[i].coord.t[1] = 0;
        D_80102EB8[i].coord.t[2] = 0xA80;
    }
    for (i = 16; i < 18; i++) {
        D_80103458[i].vx = 0;
        D_80103458[i].vy = 0x800;
        D_80103458[i].vz = 0;
    }
    D_80102EB8[16].coord.t[0] = 0x400;
    D_80102EB8[16].coord.t[1] = -0x600;
    D_80102EB8[16].coord.t[2] = -0x1400;
    D_80102EB8[17].coord.t[0] = -0x400;
    D_80102EB8[17].coord.t[1] = -0x600;
    D_80102EB8[17].coord.t[2] = -0x1400;
}
