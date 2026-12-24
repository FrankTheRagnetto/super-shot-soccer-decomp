/* player_stop_stand - Stops a player dead on the spot and puts him in his standing pose (animation 0), used whenever a behaviour ends with him standing still. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef int s32;
typedef struct { char pad[0x30]; s32 a; s32 b; } S;
void player_anim_start_turned(S *, s32, s32, s32, s32, s32);
void player_stop_stand(S *arg0, u8 arg1) {
    arg0->a = 0;
    arg0->b = 0;
    player_anim_start_turned(arg0, arg1, 0, 0x100, 0xE3, 0);
}
