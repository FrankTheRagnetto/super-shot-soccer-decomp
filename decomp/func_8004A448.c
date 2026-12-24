/* special26_wind - Special move kind 26 (teams 17, 23, 28): for about 11.5 seconds a wind pushes every high ball along the length of the pitch, stronger when the ball is higher. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x20 - 0x08];
    s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0xD1 - 0x38];
    u8 unkD1;
    u8 padD2[0x100 - 0xD2];
} Obj;
extern Obj D_800F7D28[];
extern u16 D_800FB536;
extern u8 D_800ECDF8;
int func_80026070();
int func_80075D48();
int rsin();
int rcos_v3();
int ratan2_v4();
int SquareRoot0_v3();
int func_80079F84();
int func_800149AC();
int func_80045ADC();
int func_80014AE0();

void func_8004A448(u8 arg0) {
    s32 i;
    s32 v;
    s32 sx;
    s32 spd;
    s16 ang;
    s32 z;
    u8 st;

    for (i = 0; i < 0x2B2; i++) {
        z = D_800F7D28[23].z;
        st = D_800F7D28[23].unkD1;
        if (z > 0x44443 && st != 0xB && st != 4 && st != 9 && D_800FB536 == 9 && D_800ECDF8 == 1) {
            v = z - 0x44444;
            if (v > 0x444443) {
                v = 0x444443;
            }
            if (func_80026070(arg0) == 0) {
                v = func_80075D48(v, 0x2B);
            } else {
                v = func_80075D48(v, -0x22);
            }
            ang = D_800F7D28[23].heading;
            spd = D_800F7D28[23].speed;
            sx = func_80075D48(rsin(ang), spd);
            spd = func_80075D48(rcos_v3(ang), spd);
            if (sx > 0) {
                if (v > 0) {
                    v = func_80075D48(v, 0x600);
                }
            } else if (v < 0) {
                v = func_80075D48(v, 0x600);
            }
            if ((u32)(sx + 0xC7FFF) < 0x18FFFF) {
                sx += v;
            }
            ang = ratan2_v4(sx, spd);
            spd = SquareRoot0_v3((sx >> 12) * (sx >> 12) + (spd >> 12) * (spd >> 12)) << 12;
            if (spd < 0xA000 && D_800F7D28[23].gravity == 0) {
                D_800F7D28[23].gravity = 0x1000;
            }
            func_80079F84(ang, spd, D_800F7D28[23].accel, D_800F7D28[23].vz, D_800F7D28[23].gravity, 0);
        }
        func_800149AC(1);
    }
    func_80045ADC(arg0);
    func_80014AE0();
}
