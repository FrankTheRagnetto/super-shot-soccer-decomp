/* bracket_player_in_lower_half - Tells whether the player's team is in the second half of the 16-team bracket, so the bracket screen opens on the half that holds his team. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;

extern u16 D_800F0E8E;
extern u8 D_800F9AD8[];

s32 bracket_player_in_lower_half(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_800F0E8E == D_800F9AD8[i]) {
            break;
        }
    }
    return !(i < 8);
}
