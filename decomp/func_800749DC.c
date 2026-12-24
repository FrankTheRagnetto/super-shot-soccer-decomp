/* tim_clut_list_load - Sends the colour palettes of a list of pictures into video memory. */
#include "m2c_macros.h"
typedef unsigned int u32; typedef short s16;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u32 pmode; s16 px, py, pw, ph; u32 *pixel; s16 cx, cy, cw, ch; u32 *clut; } GsIMAGE;
extern GsIMAGE D_80102888;
void GsGetTimInfo(u32 *, GsIMAGE *);
void LoadImage(RECT *, u32 *);
void tim_clut_list_load(u32 *p) {
    RECT r;
    while (*p == 0x10) {
        p++;
        GsGetTimInfo(p, &D_80102888);
        if (D_80102888.pmode & 8) {
            r.x = D_80102888.cx;
            r.y = D_80102888.cy;
            r.w = D_80102888.cw;
            r.h = D_80102888.ch;
            LoadImage(&r, D_80102888.clut);
        }
        p++;
        p += *p >> 2;
    }
}
