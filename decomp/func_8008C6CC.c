/* cd_load_queue_push_file - Adds a file to the CD job's background loading queue, to be read from the disc into a given memory place; nothing in the game uses it. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 a; u8 pad; u16 b; s32 c; s32 d; } E;
extern u8 D_80104788; extern E D_80107190[];
void task_sleep(int);
void cd_load_queue_push_file(u16 arg0, s32 arg1, s32 arg2) {
    while (D_80104788 >= 0xF) {
        task_sleep(1);
    }
    D_80107190[D_80104788].b = arg0;
    D_80107190[D_80104788].a = 0;
    D_80107190[D_80104788].c = arg1;
    D_80107190[D_80104788].d = arg2;
    D_80104788++;
}
