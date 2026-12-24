/* player_wanted_heading - Gives the direction a player wants to face: the controller's direction if a human drives him, otherwise his own planned direction. */
typedef short s16; typedef unsigned short u16;
typedef struct { u16 x0; char pad[8]; s16 xA; } S;
typedef struct { u16 a; u16 b; } P;
extern P D_800FC3F8;
s16 pad_direction_world(u16);
s16 player_wanted_heading(S *arg0) {
    s16 r;
    if (arg0->x0 & 4) {
        r = pad_direction_world(arg0->x0 & 3);
        if (r >= 0) {
            return r;
        }
    }
    return arg0->xA;
}
/* second function at 80051464, merged into player_wanted_heading by the split */
void L80051464(void) {
    D_800FC3F8.a = 0xFFFF;
    D_800FC3F8.b = 0xFFFF;
}
