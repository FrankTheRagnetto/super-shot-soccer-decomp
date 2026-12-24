/* outfield_restart_positions - For a restart, either sends every outfield player at once to his restart position (arg 1) or asks them all to resume normal computer play (other arg). */
typedef int s32; typedef signed char s8; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u16 flags; char pad[0xFE]; } P;
extern P D_800F7D28[];
void player_set_action(s8, s32, u8);
void outfield_restart_positions(s8 arg0) {
    u16 i;
    for (i = 0; i < 0x16; i++) {
        if ((D_800F7D28[i].flags & 0x8000) && i != 0 && i != 0xB) {
            if (arg0 == 1) {
                player_set_action(1, 0, i);
            } else {
                player_set_action(arg0, 2, i);
            }
        }
    }
}
