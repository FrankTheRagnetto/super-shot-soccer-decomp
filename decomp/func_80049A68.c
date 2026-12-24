/* special_barrier_wall_task - Background job for the specials that put something on the pitch or guard the goal: runs the barrier (kind 23), the two walls (kinds 24 and 25) or the goalkeeper's wall (kind 31), then ends the special. */
typedef unsigned char u8; typedef int s32;
void special_shot_finish(u8);
void special23_barrier_repel(u8);
void special31_keeper_wall_wait(u8);
void special_wall_block(u8 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void task_exit(void);

void special_barrier_wall_task(u8 arg0, u8 arg1) {
    switch ((u8)(arg1 / 3)) {
    case 0x17:
        special23_barrier_repel(arg0);
        special_shot_finish(arg0);
        break;
    case 0x1F:
        special31_keeper_wall_wait(arg0);
        special_shot_finish(arg0);
        break;
    case 0x18:
        special_wall_block(arg0, arg1, 0x1DDDDD, 0, 0x2000, 0x2000);
        special_shot_finish(arg0);
        break;
    case 0x19:
        special_wall_block(arg0, arg1, 0x7FFFFD, 0x111110, 0, 0xA000);
        special_shot_finish(arg0);
        break;
    }
    task_exit();
}
