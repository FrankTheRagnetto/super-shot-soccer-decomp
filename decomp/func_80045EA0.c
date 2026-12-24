/* replay_special_end_interrupted - In a replay, when a recorded special shot was cut short (player knocked down, keeper caught it), plays its interrupted-ending effect (if any) and puts the normal colours back. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800D16E8[];
void D_800515CC(void);
s32 task_is_active(s32); void task_start_arg3(void (*)(void), s32, u8, s32, s32); void special_palette_restore(void);
void replay_special_end_interrupted(u8 arg0, s32 arg1) {
    s32 id = 11;
    s32 r;
    if (arg0 < 11) {
        id = 10;
    }
    r = task_is_active(id);
    if (r == 1 && D_800D16E8[arg1 / 3] != 0xFF) {
        task_start_arg3(D_800515CC, id, arg0, arg1, r);
    }
    special_palette_restore();
}
