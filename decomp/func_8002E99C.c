/* player_task_stop - Stops the behaviour routine of one match object. */
typedef int s32; typedef unsigned char u8;
typedef struct { char pad[0xBF]; u8 b; char pad2[0x40]; } P;
void func_800147A8(s32);
void func_8002E99C(u8 arg0) {
    func_800147A8(arg0 + 0x10);
}
