/* tim_pixels_load_at - Copies a picture's pixels into video memory at the given spot and waits until done. */
#include "m2c_macros.h"
typedef unsigned long u_long; typedef unsigned short u_short;
typedef struct { short x, y, w, h; } RECT;
typedef struct { u_long pmode; short px, py; u_short pw, ph; u_long *pixel; short cx, cy; u_short cw, ch; u_long *clut; } GsIMAGE;
void GsGetTimInfo(u_long *, GsIMAGE *);
void LoadImage2(RECT *, u_long *);
int DrawSync_v2(int);
void tim_pixels_load_at(int arg0, int arg1, int arg2) {
    RECT r;
    GsIMAGE im;
    GsGetTimInfo((u_long *)(arg0 + 4), &im);
    r.x = arg1;
    r.y = arg2;
    r.w = im.pw;
    r.h = im.ph;
    LoadImage2(&r, im.pixel);
    DrawSync_v2(0);
}
