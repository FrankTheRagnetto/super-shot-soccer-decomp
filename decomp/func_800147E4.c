/* task_return_exit - The place a job's routine returns to when it finishes: it closes that job's slot. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 w;
    u8 pad[0x1E];
} Rec20;

extern s32 D_800D079C;
void task_exit(void);

void task_return_exit(void) {
    task_exit();
}

s32 task_stack_table_end_get(void) {
    return D_800D079C - 0x400;
}
