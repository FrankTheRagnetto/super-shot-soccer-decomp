/* formation_zone_update_rev - Same as the zone update but for the team playing towards the other goal (zones counted from the other end). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; u8 pad04[0xCA - 4]; u8 formation; u8 padCB[0x100 - 0xCB];
} Obj;
extern Obj D_800F7D28[24];
extern u16 D_800F0E94;
extern s8 D_800FB609;

s32 formation_zone_update_rev(s32 x, s32 y)
{
    s32 zone;
    Obj *o;
    s32 i;

    zone = x > -0x1569CFD;
    if (x > -0xED242A) zone++;
    if (x > -0x83C12F) zone++;
    if (x > 0x1A5E34) zone++;
    if (x > 0x83C12F) zone++;
    if (x > 0xED242A) zone++;
    if (x > 0x1569CFD) zone++;
    if (y < 0xB8A94A) zone += 8;
    if (y < 0x4F1A9E) zone += 8;
    if (y < -0x4F1A9E) zone += 8;
    if (y < -0xB8A94A) zone += 8;
    if (D_800F0E94 != zone || D_800FB609 == 1) {
        D_800F0E94 = zone;
        D_800FB609 = 0;
        o = D_800F7D28;
        for (i = 0; i < 22; i++) {
            if ((u8)(o->action - 0x10) < 2) {
                o->action = 2;
            }
            o->formation = 0x3E;
            o++;
        }
        return 1;
    }
    return 0;
}
