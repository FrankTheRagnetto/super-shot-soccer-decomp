/* camera_zoom_update - Updates the scripted camera's zoom each frame: either tied to the camera's distance, or changed at its own speed until it reaches the wanted value. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern u8 D_801028E6;
extern u8 D_801028D3;
extern s32 D_801028A8;
extern s32 D_8010292C;
extern s32 D_800F0FA8;
extern s16 D_80102930;
extern s16 D_8010294A;
extern s16 D_80102966;

int func_80075D48();
void func_800AC268();

void func_80078448(void)
{
    s16 old;
    s16 v;

    if (D_801028E6 == 1) {
        D_800F0FA8 = (D_800F0FA8 + (func_80075D48(D_801028A8, D_8010292C) >> 12)) >> 1;
        func_800AC268(D_800F0FA8);
        return;
    }
    if (D_801028D3 & 8) {
        v = D_80102930;
        if (v != 0) {
            if (D_800F0FA8 < D_80102966) {
                if (v > 0) {
                    D_800F0FA8 += v;
                } else {
                    D_800F0FA8 -= v;
                }
                if (!(D_800F0FA8 < D_80102966)) {
                    D_8010294A = 0;
                    D_800F0FA8 = D_80102966;
                    D_80102930 = 0;
                    D_801028D3 ^= 8;
                }
            } else {
                if (v > 0) {
                    D_800F0FA8 -= v;
                } else {
                    D_800F0FA8 += v;
                }
                if (!(D_80102966 < D_800F0FA8)) {
                    D_8010294A = 0;
                    D_800F0FA8 = D_80102966;
                    D_80102930 = 0;
                    D_801028D3 ^= 8;
                }
            }
        }
    } else {
        D_800F0FA8 += D_80102930;
    }
end:
    old = D_80102930;
    D_80102930 += D_8010294A;
    if (D_8010294A < 0) {
        if (old < 0) {
            if (D_80102930 < 0) {
                goto call;
            }
        } else if (D_80102930 >= 0) {
            goto call;
        }
        D_8010294A = 0;
        D_80102930 = 0;
    }
call:
    func_800AC268(D_800F0FA8);
}
