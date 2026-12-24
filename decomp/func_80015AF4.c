/* task_idle_forever - A background job that does nothing, just sleeping one frame at a time forever. */
typedef int s32; typedef unsigned char u8;
void func_800149AC(s32);
void func_80015AF4(void) {
    while (1) {
        func_800149AC(1);
    }
}
