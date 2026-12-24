/* task_start_arg1 - Starts a background task and hands it one value to work with. */
typedef int s32; typedef short s16; typedef unsigned short u16;
typedef struct { u16 a; s16 b; s32 c; s32 d; s32 e; s32 f; char pad[0xC]; } S;
extern S D_800F9598[];
extern u16 D_800F9594;
void task_setup(s32, s32);
void task_yield_to_scheduler(void);
void task_start_arg1(s32 arg0, s32 arg1, s32 arg2) {
    D_800F9598[arg1].f = arg2;
    task_setup(arg0, arg1);
    if (arg1 == D_800F9594) {
        task_yield_to_scheduler();
    }
}
