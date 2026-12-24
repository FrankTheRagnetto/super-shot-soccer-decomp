/* player_task_stop - Stops the behaviour routine of one match object. */
typedef int s32; typedef unsigned char u8;
typedef struct { char pad[0xBF]; u8 b; char pad2[0x40]; } P;
void task_kill(s32);
void player_task_stop(u8 arg0) {
    task_kill(arg0 + 0x10);
}
