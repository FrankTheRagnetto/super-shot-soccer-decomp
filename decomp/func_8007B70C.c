/* player_past_attack_line - Tells whether a player has gone far enough up the pitch toward the goal he attacks (0 = yes, -1 = not yet). */
typedef unsigned char u8; typedef int s32;

typedef struct { u8 pad[0x18]; s32 x; } Obj;

s32 player_attack_dir(u8);

s32 player_past_attack_line(Obj *o, u8 team) {
    if (!player_attack_dir(team)) {
        if (o->x > -0xB851F0) {
            return -1;
        }
    } else if (o->x <= 0xB851EF) {
        return -1;
    }
    return 0;
}
