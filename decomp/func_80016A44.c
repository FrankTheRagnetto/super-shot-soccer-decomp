/* bracket_blink_player - Makes the player's team marker on the bracket blink. */
typedef unsigned char u8; typedef unsigned short u16;
extern u16 D_800F9AC0; extern u8 D_800F9AE8;
void sprite_hide(u8);
void sprite_show(u8);
void bracket_blink_player(void) {
    D_800F9AC0++;
    if (D_800F9AC0 >= 0x10) {
        if ((D_800F9AC0 & 0xF) == 0) {
            sprite_hide(D_800F9AE8);
        } else if ((D_800F9AC0 & 0xF) == 8) {
            sprite_show(D_800F9AE8);
        }
    }
}
