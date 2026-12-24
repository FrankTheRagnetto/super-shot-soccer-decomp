/* camera_blend_start_unused - Would start a timed glide of the match camera from a given distance and angle back to the normal view; nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { u16 id; u8 pad[0x12]; s32 a; s32 b; s32 c; s32 d; u8 pad2[0x34 - 0x24]; } S;
typedef struct { s32 v0, v1, v2, v3; } T;
extern u8 D_801028FC;
extern T D_80102908;
extern s32 D_8010293C;
extern s32 D_80102980;
extern s32 D_80102970;
extern s16 D_8010297C;
extern S D_800DA284[];

void camera_blend_start_unused(s32 arg0, s16 arg1, s32 arg2, s32 arg3) {
    D_8010293C = arg2;
    D_80102980 = arg0;
    D_80102970 = arg3;
    if (arg1 == 0) {
        D_8010297C = D_800DA284[D_801028FC].id;
    } else {
        D_8010297C = arg1;
    }
    D_80102908.v2 = 0xFEDDE000;
    D_80102908.v3 = 0x1222000;
    D_80102908.v0 = 0x1C00000;
    D_80102908.v1 = 0xFE400000;
}
