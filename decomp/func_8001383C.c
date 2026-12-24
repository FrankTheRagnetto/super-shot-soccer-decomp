/* archive_check_stub - Empty check on a file just read from the disc that always answers OK (leftover of a removed integrity check). */
typedef int s32; typedef unsigned short u16; typedef unsigned char u8;
extern u16 D_800F0FB0[];
s32 archive_check_stub(void) {
    return 0;
}
u16 pad_get_buttons(u8 arg0) {
    return D_800F0FB0[arg0];
}
