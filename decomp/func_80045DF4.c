/* replay_special_end_normal - In a replay, when a recorded special shot ends normally, plays its closing effect (if that shot has one) and puts the normal colours back. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800D16C4[];
void D_800515CC(void);
s32 task_is_active(s32); void task_start_arg3(void (*)(void), s32, u8, s32, s32); void special_palette_restore(void);
void replay_special_end_normal(u8 arg0, s32 arg1) {
    s32 id = 11;
    s32 r;
    if (arg0 < 11) {
        id = 10;
    }
    r = task_is_active(id);
    if (r == 1 && D_800D16C4[arg1 / 3] != 0xFF) {
        task_start_arg3(D_800515CC, id, arg0, arg1, r);
    }
    special_palette_restore();
}
