/* players_reset_for_scene - Stops all 22 players and the ball, pulls anyone outside the pitch back inside, and leaves nobody controlling the ball. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    s16 unk08; s16 unk0A; s16 unk0C; s16 pad0E;
    s16 unk10; s16 pad12; s16 unk14; s16 pad16;
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x70 - 0x38];
    u8 unk70;
    u8 pad71[0x100 - 0x71];
} Obj;
extern Obj D_800F7D28[24];
extern u8 D_800F9530[];
extern u8 D_800E974C, D_800E974D, D_800F0F42;

void players_reset_for_scene(void)
{
    u16 i;

    for (i = 0; i < 0x16; i++) {
        D_800F7D28[i].flags = 0x2000;
        D_800F7D28[i].action = 0;
        D_800F7D28[i].unk02 = 0;
        D_800F7D28[i].z = D_800F7D28[i].vz = 0;
        D_800F7D28[i].gravity = 0x666;
        D_800F7D28[i].accel = 0;
        D_800F7D28[i].speed = 0;
        D_800F7D28[i].unk70 = 0;
        D_800F7D28[i].unk14 = 0;
        D_800F7D28[i].unk10 = 0;
        D_800F7D28[i].spin = D_800F7D28[i].heading = D_800F7D28[i].unk0A;
        if (D_800F7D28[i].x > 0x1C00000) {
            D_800F7D28[i].x = 0x1B77778;
        }
        if (D_800F7D28[i].x < -0x1C00000) {
            D_800F7D28[i].x = -0x1B77778;
        }
        if (D_800F7D28[i].y < -0x1222000) {
            D_800F7D28[i].y = -0x1199778;
        }
        if (D_800F7D28[i].y > 0x1222000) {
            D_800F7D28[i].y = 0x1199778;
        }
        D_800F9530[i] = 0;
    }
    D_800F7D28[23].vz = 0;
    D_800F7D28[23].z = 0;
    D_800F7D28[23].accel = 0;
    D_800F7D28[23].speed = 0;
    D_800F9530[23] = 0;
    D_800E974C = D_800E974D = 0x1F;
    D_800F0F42 = 0x17;
}
