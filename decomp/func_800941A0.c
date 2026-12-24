/* script_stop - Stops the 2D screen animation and clears its 9 channels. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 a; char pad[0x2F]; } S;
extern S D_80116400[];
void task_kill(s32);
void script_stop(void) {
    s32 i;
    task_kill(6);
    for (i = 8; i >= 0; i--) {
        D_80116400[i].a = 0;
    }
}
