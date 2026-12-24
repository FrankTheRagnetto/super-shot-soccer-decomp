/* nearest_of_ten_players_to_point_unused - Would find which of ten players (from a given number, e.g. one team's outfield players) stands closest to a spot on the pitch; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; char pad[0x16]; s32 x18; s32 x1C; char pad2[0xE0]; } P;
extern P D_800F7D28[];
s32 nearest_of_ten_players_to_point_unused(u16 arg0, s32 arg1, s32 arg2) {
    u32 min = -1;
    u16 i;
    s32 best;
    for (i = arg0; i < arg0 + 10; i++) {
        if (D_800F7D28[i].flags & 0x8000) {
            s32 x = (arg1 - D_800F7D28[i].x18) >> 12;
            s32 z = (arg2 - D_800F7D28[i].x1C) >> 12;
            u32 d = x * x + z * z;
            if (d < min) {
                min = d;
                best = i;
            }
        }
    }
    return best;
}
