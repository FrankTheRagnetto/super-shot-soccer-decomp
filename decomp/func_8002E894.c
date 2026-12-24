/* match_pause_object_tasks - Freezes the jobs of the 24 match objects except number 22. */
typedef unsigned short u16;
int task_pause();
void match_pause_object_tasks(void) {
    u16 i;
    for (i = 0; i < 0x18; i++) {
        if (i != 0x16) {
            task_pause(i + 0x10);
        }
    }
}
