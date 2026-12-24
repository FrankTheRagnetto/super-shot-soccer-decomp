/* cam_script_read_word_mirrored - Reads the next 4-byte number from the running camera script, flipped when the action happens on the other side of the pitch. */
typedef unsigned char u8; typedef int s32;
extern s32 D_801028D4; extern u8 D_80102938; extern u8 D_8010296E;
s32 read_be32(s32);
s32 cam_script_read_word_mirrored(void) {
    s32 v = read_be32(D_801028D4);
    D_801028D4 += 4;
    if (D_80102938 == 1 && D_8010296E == 1) {
        return -v;
    }
    return v;
}
