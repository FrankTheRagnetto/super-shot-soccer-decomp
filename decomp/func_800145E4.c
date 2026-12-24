/* task_start_arg2 - Starts a background task and hands it two values to work with. */
typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 a; char pad[0xE]; s32 x10; s32 x14; char pad2[8]; } E;
extern u16 D_800F9594; extern E D_800F9598[];
void task_setup(s32, s32);
void task_yield_to_scheduler(void);
void task_start_arg2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800F9598[arg1].x10 = arg2;
    D_800F9598[arg1].x14 = arg3;
    task_setup(arg0, arg1);
    if (arg1 == D_800F9594) {
        task_yield_to_scheduler();
    }
}
