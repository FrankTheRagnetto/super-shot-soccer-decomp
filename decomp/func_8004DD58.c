/* anim_wait_end - Waits frame by frame until a character's current animation has finished, unless it is a looping one. */
typedef unsigned char u8;
typedef struct { char pad[0x70]; u8 x70; } S;
void task_sleep(int);
void anim_wait_end(S *arg0) {
    if (!(arg0->x70 & 0x40)) {
        while (!(arg0->x70 & 0x80)) {
            task_sleep(1);
        }
    }
}
