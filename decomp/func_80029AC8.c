/* pitch_zone_bounds - Gives the edges of one pitch zone (8 lengthways x 5 across) as seen by the given player's team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern s32 D_800D10D4[];
extern s32 D_800D10F8[];
s32 player_attack_dir(u16);

void pitch_zone_bounds(u16 arg0, u16 arg1, s32 *arg2, s32 *arg3) {
    s32 a;
    u16 b;

    if (player_attack_dir(arg0) == 0) {
        a = arg1 & 7;
        b = (arg1 & 0x38) >> 3;
    } else {
        a = ~arg1 & 7;
        b = 4 - ((arg1 & 0x38) >> 3);
    }
    arg2[0] = D_800D10D4[a];
    arg2[1] = D_800D10D4[a + 1];
    arg3[0] = D_800D10F8[b];
    arg3[1] = D_800D10F8[b + 1];
}
