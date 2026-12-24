/* opponent_in_special_dribble - Tells a computer player whether the opposing team's controlled player is in the middle of a special dribble move, so the computer can hold back instead of rushing in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; u8 pad[0xFE]; } P;
extern P D_800F7D28[];
extern u8 D_800E974C, D_800E974D;

s32 opponent_in_special_dribble(u32 arg0) {
    s32 var_a1;

    var_a1 = -1;
    if ((u32) (arg0 & 0xFF) < 0xBU) {
        if (D_800F7D28[D_800E974D].flags & 0x400) {
            var_a1 = 0;
        }
    } else if (D_800F7D28[D_800E974C].flags & 0x400) {
        var_a1 = 0;
    }
    return var_a1;
}
