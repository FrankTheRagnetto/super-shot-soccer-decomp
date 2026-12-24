/* task_idle_forever - A background job that does nothing, just sleeping one frame at a time forever. */
typedef int s32; typedef unsigned char u8;
void task_sleep(s32);
void task_idle_forever(void) {
    while (1) {
        task_sleep(1);
    }
}
