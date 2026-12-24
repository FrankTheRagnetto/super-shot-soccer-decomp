/* bracket_markers_move_up - Animation step of the bracket: lifts the markers of the teams that won up one level, 2 pixels a frame, while the player's marker keeps blinking. */
typedef signed char s8; typedef int s32;
typedef struct { s32 x; s32 y; } V;
void sprite_vec_get(s8, s32, V *); void sprite_vec_set(s8, s32, V *); void bracket_blink_player(void); void task_sleep(s32);
void bracket_markers_move_up(s32 arg0, s32 arg1, s8 *arg2) {
    V v;
    s32 i, j;
    s32 n = arg0 >> 1;
    for (i = 0; i < n; i++) {
        for (j = 0; j < arg1; j++) {
            if (arg2[j] > 0) {
                sprite_vec_get(arg2[j], 0, &v);
                v.y -= 0x2000;
                sprite_vec_set(arg2[j], 0, &v);
            }
        }
        bracket_blink_player();
        task_sleep(1);
    }
}
