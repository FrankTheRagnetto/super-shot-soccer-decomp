/* task_is_active - Tells whether a task slot is still busy (running or sleeping). */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 w;
    u8 pad[0x1E];
} Rec20;

extern Rec20 D_800F9598[];
extern s32 D_800D079C;

s32 task_is_active(s32 i) {
    return D_800F9598[i].w >= 0x80;
}

s32 task_stack_table_end_get(void) {
    return D_800D079C - 0x400;
}
