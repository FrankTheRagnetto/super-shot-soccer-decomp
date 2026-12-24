/* pad_read_loose_ball_command - Reads what the human player asks when nobody has the ball: a special move allowed on a loose ball (L1 + triangle/square/cross, his slots 3-5) or one of the three action buttons for a first-time kick. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u16 D_800F77BC[2];
extern u16 D_800F0FB0[2];
extern u16 D_800F7D0C[];
extern u16 D_800F7910[];
extern u16 D_800F77C4[];
u32 special_shot_available();
u8 pad_read_loose_ball_command(u16 arg0, u16 arg1)
{
  u8 ret;
  long new_var2;
  int new_var;
  u32 k;
  ret = 0;
  new_var = D_800F77BC[arg1] & 4;
  if (new_var)
  {
    k = 0x6A;
    if (D_800F0FB0[arg1] & 0x10)
    {
      k = special_shot_available((u8) arg0, 3, 1);
    }
    else
      if (D_800F0FB0[arg1] & 0x80)
    {
      k = special_shot_available((u8) arg0, 4, 1);
    }
    else
      if (D_800F0FB0[arg1] & 0x40)
    {
      k = special_shot_available((u8) arg0, 5, 1);
    }
    if (k == 0x6A)
    {
      return new_var2 = ret;
    }
    switch ((u8) (k / 3))
    {
      case 5:

      case 0x17:

      case 0x18:

      case 0x19:

      case 0x1A:

      case 0x1F:

      case 0x20:
        ret = k | 0x80;
        break;

    }

  }
  else
    if (D_800F0FB0[arg1] & D_800F7D0C[arg1])
  {
    ret = 1;
  }
  else
    if (D_800F0FB0[arg1] & D_800F7910[arg1])
  {
    ret = 2;
  }
  else
    if (D_800F0FB0[arg1] & D_800F77C4[arg1])
  {
    ret = 3;
  }
  return ret;
}
