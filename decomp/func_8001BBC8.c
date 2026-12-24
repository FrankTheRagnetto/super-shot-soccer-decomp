/* stadium_flags_visibility_reset - Decides which of the ten waving flags around the stadium are shown: all of them normally, the first three hidden for camera modes 3-5. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8; typedef int s32;

extern u8 D_800FA4A8[10];
extern u8 D_801028D2;
extern u8 D_800F7853;

void stadium_flags_visibility_reset(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        D_800FA4A8[i] = 0;
    }
    i = 0;
    if (D_801028D2 >= 3 && D_801028D2 < 6) {
        i = 3;
    }
    for (; i < 10; i++) {
        D_800FA4A8[i] = D_800F7853;
    }
}
