/* player_ball_contact_get - Checks whether the ball is touching a player this frame, and tells whether it is at his body, at his tracked foot or at his tracked hand. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x; s32 y; s32 z; } Vec;
typedef struct { s16 v[3]; u8 pad[0x32]; } Slot;
extern u32 D_800E9780[];
typedef struct { u8 pad[0x1718]; s32 x; s32 z; s32 y; } World;
extern World D_800F7D28;
extern u8 D_800F0FAD;
extern u8 D_800F0F41;
extern Vec D_800FB520;
extern Vec D_800FB510;
int rsin();
int rcos_v3();
int fixed_div();
#define BX D_800F7D28.x
#define BZ D_800F7D28.z
#define BY D_800F7D28.y

u8 player_ball_contact_get(u8 *arg0, s32 arg1) {
    s32 x, z;
    u8 res;
    s16 a;
    s32 s, c;
    Slot *p;
    u8 i;
    s32 dx, dz, dy;

    res = 0;
    if (D_800E9780[arg1] <= 0x1C638) {
        a = *(s16 *)(arg0 + 0xA);
        s = rsin(a);
        c = rcos_v3(a);
        i = arg0[0x73] >> 1;
        p = *(Slot **)(arg0 + 0x88);
        p += i;
        x = c * p->v[0] + s * p->v[2];
        z = s * p->v[0] + c * p->v[2];
        x += *(s32 *)(arg0 + 0x18);
        z += *(s32 *)(arg0 + 0x1C);
        if ((u32)(fixed_div(-*(s32 *)(arg0 + 0x20) - (p->v[1] << 12) - BY, *(s32 *)(arg0 + 0x64)) + 0x44443) <= 0xCCCCA) {
            dx = (x - BX) >> 12;
            dz = (z - BZ) >> 12;
            res = dx * dx + dz * dz < 0x2E69;
        }
        if (arg1 == D_800F0FAD) {
            dx = (D_800FB520.x - BX) >> 12;
            dz = (D_800FB520.z - BZ) >> 12;
            dy = (-D_800FB520.y - BY) >> 12;
            if (dx * dx + dz * dz + dy * dy < 0xE89) {
                res |= 4;
            }
        }
        if (arg1 == D_800F0F41) {
            dx = (D_800FB510.x - BX) >> 12;
            dz = (D_800FB510.z - BZ) >> 12;
            dy = (-D_800FB510.y - BY) >> 12;
            if (dx * dx + dz * dz + dy * dy < 0x8A1) {
                res |= 2;
            }
        }
    }
    return res;
}
