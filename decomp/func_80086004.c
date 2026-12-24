typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

typedef struct TrailPoint {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} TrailPoint;

extern TrailPoint D_800F7918[48];

s32 func_80026070(u8);

s32 func_80086004(u8 team, u8 *out)
{
    u16 i;

    if (func_80026070(team) == 0) {
        for (i = 0; i < 0x30; i++) {
            if (D_800F7918[i].x > 0x1C00000 && D_800F7918[i].x < 0x1CF5C21
                && D_800F7918[i].y > -0x21E098 && D_800F7918[i].y < 0x21E098
                && D_800F7918[i].z < 0x162FC9) {
                *out = i;
                return 0;
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            if (D_800F7918[i].x < -0x1C00000 && D_800F7918[i].x > -0x1CF5C21
                && D_800F7918[i].y > -0x21E098 && D_800F7918[i].y < 0x21E098
                && D_800F7918[i].z < 0x162FC9) {
                *out = i;
                return 0;
            }
        }
    }
    return -1;
}
