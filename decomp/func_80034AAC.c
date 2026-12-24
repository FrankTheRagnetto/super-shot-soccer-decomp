/* tackle_duel_roll - Rolls the dice when a defender challenges the ball carrier from the side or behind: the defender's tackling against the carrier's ball-keeping, with a penalty for bad angles, decides who wins. */
typedef unsigned char u8; typedef int s32;
s32 player_keep_ball_get(u8); s32 player_tackle_get(u8); s32 fixed_mul(s32, s32); s32 fixed_div(s32, s32); u8 rand_byte(void);
s32 tackle_duel_roll(u8 arg0, u8 arg1, s32 arg2) {
    s32 a, b, s;
    u8 r;
    a = player_keep_ball_get(arg1) << 12;
    b = fixed_mul(player_tackle_get(arg0) << 12, arg2);
    s = a + b;
    r = rand_byte();
    if (s >= 0x1000) {
        if (r < (u8)(fixed_mul(b, fixed_div(0x100000, s)) >> 12)) {
            return 0;
        }
    } else if (r < 0x7F) {
        return 0;
    }
    return -1;
}
