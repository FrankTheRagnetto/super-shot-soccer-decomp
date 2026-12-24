/* task_set_sleep - Changes how many frames a sleeping job still has to wait; used only by the left-in developer cheat to freeze two jobs for 15 seconds. */
typedef int s32; typedef short s16; typedef unsigned short u16;
typedef struct { u16 a; s16 b; char pad[0x1C]; } S;
extern S D_800F9598[];
void task_set_sleep(s32 arg0, s32 arg1) {
    S *p;
    S *b = D_800F9598;
    p = b + arg0;
    if (p->a == 0x80) {
        p->b = arg1;
    }
}
