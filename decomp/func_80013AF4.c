/* pad_reset_all - Forgets every button state of both controllers, so buttons held during an action replay do not leak into the match when it resumes. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern s16 D_800F0FA0[]; extern s16 D_800F0FB0[]; extern s16 D_800F77BC[];
void pad_clear_history(u8);
void pad_reset_all(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        pad_clear_history(i);
        D_800F0FA0[i] = 0;
        D_800F0FB0[i] = 0;
        D_800F77BC[i] = 0;
    }
}
