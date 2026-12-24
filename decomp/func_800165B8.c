/* bracket_markers_advance - Plays the bracket animation for one half: round by round, moves the markers of the teams that won up and inwards to where they now stand. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800F9AD0;
extern u8 D_800F9AD8[];
extern u8 D_800F9AC2[];
extern u8 D_800F9AC4[];
extern u8 D_800F9AC8[];
int bracket_markers_move_up();
int bracket_markers_close_in();
void bracket_markers_advance(s32 arg0)
{
  u8 buf[16];
  u8 c;
  s32 n;
  s32 j;
  s32 k;
  s32 off;
  for (n = 0x10; n != D_800F9AD0; n >>= 1)
  {
    off = (arg0 == 1) * 8;
    for (j = 0; j < 8; j++)
    {
      buf[j] = 0;
    }

    switch (n)
    {
      case 0x10:
        for (j = 0; j < 8; j++)
      {
        c = D_800F9AD8[j + off];
        for (k = 0; k < 8; k++)
        {
          if (c == D_800F9AC8[k])
          {
            buf[j] = (j + off) + 0x64;
          }
        }

      }

        bracket_markers_move_up(0x44, 8, buf);
        bracket_markers_close_in(0x20, 8, buf, 1);
        break;

      case 8:
        for (j = 0; j < 8; j++)
      {
        c = D_800F9AD8[j + off];
        for (k = 0; k < 4; k++)
        {
          if (c == D_800F9AC4[k])
          {
            buf[j] = (j + off) + 0x64;
          }
        }

      }

        bracket_markers_move_up(0x38, 8, buf);
        bracket_markers_close_in(0x40, 8, buf, 2);
        break;

      case 4:
        for (j = 0; j < 8; j++)
      {
        c = D_800F9AD8[j + off];
        for (k = 0; k < 2; k++)
        {
          if (c == D_800F9AC2[k])
          {
            buf[j] = (j + off) + 0x64;
          }
        }

      }

        bracket_markers_move_up(0x44, 8, buf);
        bracket_markers_close_in(0x80, 8, buf, 4);
        break;

    }

  }

}
