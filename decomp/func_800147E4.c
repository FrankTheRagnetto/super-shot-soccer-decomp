/* task_return_exit - The place a job's routine returns to when it finishes: it closes that job's slot. */
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 w;
    u8 pad[0x1E];
} Rec20;

extern s32 D_800D079C;
void func_80014AE0(void);

void func_800147E4(void) {
    func_80014AE0();
}

s32 func_8001483C(void) {
    return D_800D079C - 0x400;
}
