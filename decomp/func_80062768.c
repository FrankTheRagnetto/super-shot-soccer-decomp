/* fx_side_pieces_park - Puts the two side pieces of the goal-scene 3D model back in their usual place and hides them, after a special-shot effect or goal scene has borrowed them. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;

typedef struct { u32 flags; int pad[4]; } V;
typedef struct { u32 flg; short m[3][3]; short pad; s32 t[3]; u8 rest[0x50 - 0x24]; } GsCOORDINATE2;

extern V D_80102DF8[2];
extern GsCOORDINATE2 D_80102EB8[];

void goal_scene_side_pieces_show(int);

void fx_side_pieces_park(void) {
    V *p = D_80102DF8;

    D_80102EB8[16].t[0] = 0x400;
    D_80102EB8[16].t[1] = -0x600;
    D_80102EB8[16].t[2] = -0x1400;
    p->flags &= ~0x40;
    p++;
    D_80102EB8[17].t[0] = -0x400;
    D_80102EB8[17].t[1] = -0x600;
    D_80102EB8[17].t[2] = -0x1400;
    p->flags &= ~0x40;
    goal_scene_side_pieces_show(0);
}
