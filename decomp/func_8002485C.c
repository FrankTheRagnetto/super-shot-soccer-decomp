typedef int s32; typedef unsigned int u32; typedef unsigned short u16;
extern u16 D_800FB58C;
s32 func_8002485C(void) {
    if ((u32)((D_800FB58C & 0x1F) - 5) < 2) {
        return 0;
    }
    return -1;
}
