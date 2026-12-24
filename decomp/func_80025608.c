/* ball_place_throw_in - Puts the ball still on the sideline where it went out and sets both teams' shapes for the throw-in. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct Obj {
    u8  pad00[0x18];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x100 - 0x38];
} Obj;

extern Obj D_800F7D28[24];
extern u16 D_800F0E94;
extern u16 D_800F1072;
extern u16 D_800F1016;
extern u8 D_800F0FA7;

void formation_zone_update_fwd(s32, s32);
void formation_zone_set(s32, u8);
void team_positions_update(void);

void ball_place_throw_in(u16 p)
{
    s32 x;
    s32 y;
    s32 t;
    u16 n;

    x = D_800F7D28[23].x;
    if (x > 0x1AEEEF0) {
        x = 0x1AEEEF0;
    }
    if (x < -0x1AEEEF0) {
        x = -0x1AEEEF0;
    }
    if (D_800F7D28[23].y < 0) {
        y = -0x12AA888;
        t = -0x1199778;
    } else {
        y = 0x12AA888;
        t = 0x1199778;
    }
    D_800F7D28[23].x = x;
    D_800F7D28[23].y = y;
    D_800F7D28[23].vz = 0;
    D_800F7D28[23].z = 0;
    D_800F7D28[23].accel = 0;
    D_800F7D28[23].speed = 0;
    D_800F7D28[23].gravity = 0;
    formation_zone_update_fwd(x, t);
    if (D_800F0E94 < 8) {
        n = D_800F0E94;
    }
    if (D_800F0E94 >= 0x20) {
        n = D_800F0E94 - 0x18;
    }
    D_800F1016 = D_800F1072 = n + 0x32;
    if (p < 11) {
        if (D_800F0FA7 == 0) {
            D_800F1072 = 0x41 - n;
        } else {
            D_800F1016 = 0x41 - n;
        }
        n = D_800F1016;
    } else {
        if (D_800F0FA7 == 0) {
            D_800F1072 = 0x41 - n;
        } else {
            D_800F1016 = 0x41 - n;
        }
        n = D_800F1072;
    }
    formation_zone_set(1, n);
    team_positions_update();
}
