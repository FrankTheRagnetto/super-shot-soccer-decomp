/* tim_upload_offset - Copies one or more pictures and their colour palettes from memory into video memory, moved by the given offsets. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  s16 x;
  s16 y;
  s16 w;
  s16 h;
} RECT;
typedef struct 
{
  u32 pmode;
  s16 px;
  s16 py;
  u16 pw;
  u16 ph;
  u32 *pixel;
  s16 cx;
  s16 cy;
  u16 cw;
  u16 ch;
  u32 *clut;
} GsIMAGE;
extern GsIMAGE D_80102888;
void func_800AC988(u32 *, GsIMAGE *);
void func_800A8110(RECT *, u32 *);
volatile int DrawSync_v2(s32);
void func_80074890(u32 *p, s16 x, s16 y, s16 cx, s16 cy)
{
  u16 new_var;
  RECT r;
  while ((*p) == 0x10)
  {
    p++;
    {
      func_800AC988(p, &D_80102888);
      r.x = x + D_80102888.px;
      r.y = y + D_80102888.py;
      r.w = (new_var = D_80102888.pw);
      r.h = D_80102888.ph;
      func_800A8110(&r, D_80102888.pixel);
      DrawSync_v2(0);
      if (D_80102888.pmode & 8)
      {
        r.x = cx + D_80102888.cx;
        r.y = cy + D_80102888.cy;
        r.w = D_80102888.cw;
        r.h = D_80102888.ch;
        func_800A8110(&r, D_80102888.clut);
      }
      p++;
      p += (*p) >> 2;
      p += (*p) >> 2;
      D_80102888.cx++;
      D_80102888.cx--;
    }
  }

}
