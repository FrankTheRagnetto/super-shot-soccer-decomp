/* cam_script_read_angle_mirrored - Reads the next angle from the running camera script, turned half round when the action happens on the other side of the pitch. */
typedef int s32; typedef short s16; typedef unsigned char u8;
extern s32 D_801028D4;
extern u8 D_80102938, D_8010296E;
s16 read_be12(s32);
s16 cam_script_read_angle_mirrored(void) {
    s16 v = read_be12(D_801028D4);
    D_801028D4 += 2;
    if (D_80102938 == 1 && D_8010296E == 1) {
        return v + 0x800;
    }
    return v;
}
