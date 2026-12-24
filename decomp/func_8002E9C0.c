/* player_task_start - Starts a behaviour routine as the job of one match object (slot 16 + object number). */
typedef unsigned char u8; typedef int s32;
int func_800145E4();
void func_8002E9C0(s32 arg0, s32 arg1, u8 arg2) {
    func_800145E4(arg0, arg2 + 0x10, arg1, arg2);
}
