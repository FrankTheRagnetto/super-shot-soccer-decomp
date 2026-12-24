/* player_task_start - Starts a behaviour routine as the job of one match object (slot 16 + object number). */
typedef unsigned char u8; typedef int s32;
int task_start_arg2();
void player_task_start(s32 arg0, s32 arg1, u8 arg2) {
    task_start_arg2(arg0, arg2 + 0x10, arg1, arg2);
}
