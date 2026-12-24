/* camera_look_at_target_set - Works out the point the scripted camera looks at this frame (the ball, a player, halfway between the ball and the player who owns it, or a stored spot), keeps it inside the pitch limits and turns it into the camera target. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;
extern Obj D_800F7D28[24];
typedef struct { s32 vx; s32 vy; s32 vz; s32 pad; } VECTOR;
extern u8 D_801028E5;
extern u8 D_800F0F42;
extern s32 D_800FC388[];
extern s32 D_80102908[];
extern s32 D_801028C0[];
extern s32 D_801029A8[];
int fixed_mul();

void camera_look_at_target_set(s32 arg0) {
    VECTOR v;

    if (D_801028E5 == 23) {
        if (D_800F0F42 < 23) {
            v.vx = (D_800F7D28[D_800F0F42].x + D_800F7D28[23].x) >> 1;
            v.vy = (D_800F7D28[D_800F0F42].y + D_800F7D28[23].y) >> 1;
            v.vz = (D_800F7D28[D_800F0F42].z + D_800F7D28[23].z) >> 1;
        } else {
            v.vx = D_800F7D28[D_800F0F42].x;
            v.vy = D_800F7D28[D_800F0F42].y;
            v.vz = D_800F7D28[D_800F0F42].z;
        }
    } else if (D_801028E5 < 23) {
        v.vx = D_800F7D28[D_801028E5].x;
        v.vy = D_800F7D28[D_801028E5].y;
        v.vz = D_800F7D28[D_801028E5].z;
    } else if (D_801028E5 == 27) {
        v.vx = D_800FC388[0];
        v.vy = D_800FC388[1];
        v.vz = D_800FC388[2];
    }
    if (v.vz > 0x12AAAA5) {
        v.vz = 0x12AAAA5;
    }
    if (D_80102908[1] > v.vx) {
        v.vx = D_80102908[1];
    } else if (D_80102908[0] < v.vx) {
        v.vx = D_80102908[0];
    }
    if (D_80102908[2] > v.vy) {
        v.vy = D_80102908[2];
    } else if (D_80102908[3] < v.vy) {
        v.vy = D_80102908[3];
    }
    D_801028C0[0] = v.vx + D_801029A8[0];
    D_801028C0[2] = v.vy + D_801029A8[1];
    D_801028C0[1] = fixed_mul(-v.vz, arg0) - D_801029A8[2];
}
