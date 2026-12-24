/* camera_reset - Puts the camera back to a starting state looking at the ball from a given angle and distance with default limits; nothing in the game calls it. (name and description are a best reading, not yet confirmed) */
#include "m2c_macros.h"
typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
extern s32 D_801028A8;
extern s8 D_801028E4;
extern s8 D_801028E5;
extern s32 D_80102908[4];
extern S3 D_80102944;
extern V3 D_80102958;
extern V3 D_801029A8;
extern S3 D_801029B8;
void camera_eye_from_angles(void);

void camera_reset(s16 arg0, s16 arg1, s32 arg2) {
    D_801028E4 = 0;
    D_801028E5 = 0x17;
    D_801029A8.y = 0;
    D_801029A8.x = 0;
    D_801029A8.z = 0x6D3A0;
    D_801028A8 = arg2;
    D_80102944.x = D_801029B8.x = arg0;
    D_80102944.y = D_801029B8.y = arg1;
    D_80102944.z = D_801029B8.z = 0;
    D_80102958.z = 0;
    D_80102958.x = 0;
    D_80102958.y = 0;
    D_80102908[0] = 0x026AAAA7;
    D_80102908[1] = 0xFD955559;
    D_80102908[2] = 0xFE333559;
    D_80102908[3] = 0x01CCCAA7;
    camera_eye_from_angles();
}
