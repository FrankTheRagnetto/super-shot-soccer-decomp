/* camera_script_state_reset - Clears every movement, target and shake setting of the scripted camera before a scene starts, keeps the current view angles, and notes whether the scene must be mirrored for the side in play. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
extern u8 D_801028E4, D_801028E5, D_801028E6, D_8010297E, D_801029B4, D_80102938, D_801028BC, D_801028D3, D_801028EE, D_80102906, D_8010296E;
extern u8 D_800F0FA7, D_800F7C70;
extern s32 D_80102958[3], D_801028D8[3], D_801028F0[3], D_80102920[3], D_80102988[3], D_801029A8[3], D_80102908[4];
extern u16 D_80102944[3], D_801029B8[3];
extern s16 D_801028CC[3], D_801028E8[3], D_80102900[3];
extern s16 D_80102966, D_8010294A, D_80102930;
extern s32 D_801029A0, D_80102934, D_80102950, D_80102968, D_80102994, D_80102998;
int camera_eye_from_angles();

void camera_script_state_reset(void) {
    s32 y, z;
    D_801028E4 = 0;
    D_801028E5 = 0x17;
    D_80102958[2] = 0;
    D_80102958[0] = 0;
    D_80102958[1] = 0;
    D_80102944[0] = D_801029B8[0];
    y = D_801029B8[1];
    z = D_801029B8[2];
    D_80102944[1] = y;
    D_80102944[2] = z;
    camera_eye_from_angles(y, z);
    D_8010297E = 0x1F;
    D_801029B4 = 0;
    D_80102938 = 0;
    D_801028E6 = 0;
    D_801029A0 = 0;
    D_80102934 = 0;
    D_801028D8[2] = 0;
    D_801028D8[1] = 0;
    D_801028D8[0] = 0;
    D_80102950 = 0;
    D_801028F0[2] = 0;
    D_801028F0[1] = 0;
    D_801028F0[0] = 0;
    D_80102968 = 0;
    D_80102920[2] = 0;
    D_80102920[1] = 0;
    D_80102920[0] = 0;
    D_80102988[2] = 0;
    D_80102988[1] = 0;
    D_80102988[0] = 0;
    D_801028CC[2] = 0;
    D_801028CC[1] = 0;
    D_801028CC[0] = 0;
    D_801028E8[2] = 0;
    D_801028E8[1] = 0;
    D_801028E8[0] = 0;
    D_80102900[2] = 0;
    D_80102900[1] = 0;
    D_80102900[0] = 0;
    D_80102966 = 0;
    D_8010294A = 0;
    D_80102930 = 0;
    D_80102994 = 0x88888;
    D_80102998 = 0x01AAAAA3;
    D_801029A8[2] = 0;
    D_801029A8[1] = 0;
    D_801029A8[0] = 0;
    D_80102908[2] = 0xFDBBC000;
    D_80102908[3] = 0x02444000;
    D_80102908[0] = 0x03800000;
    D_80102908[1] = 0xFC800000;
    D_801028BC = 0;
    D_801028D3 = 0;
    D_801028EE = 0;
    D_80102906 = 0;
    if (D_800F0FA7 == 0) {
        if (D_800F7C70 == 0) {
            D_8010296E = 0;
        } else {
            D_8010296E = 1;
        }
    } else {
        if (D_800F7C70 == 0) {
            D_8010296E = 1;
        } else {
            D_8010296E = 0;
        }
    }
}
