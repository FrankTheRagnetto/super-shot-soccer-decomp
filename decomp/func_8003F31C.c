/* pad_read_defence_command - Reads what the human player asks while somebody has the ball and he is defending: one of his three special moves (L1 plus a button), a sliding tackle, a standing challenge, or a block when the opponent near him is kicking. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
extern u16 D_800F77BC[];
extern u16 D_800F0FB0[];
extern u16 D_800EC590[];
extern u16 D_800E961C[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];
int task_is_active();
u32 special_shot_available();
u16 angle_diff(s16, s16);
int opponent_kicker_to_block_find();
u8 pad_read_defence_command(s16 *arg0, u16 arg1, u16 arg2)
{
  u8 ret;
  u32 k;
  ret = 0;
  if (D_800F77BC[arg2] & 4)
  {
    if (task_is_active((arg1 < 0xB) ? 0xE : 0xF) == 0)
    {
    k = 0x6A;
    if (D_800F0FB0[arg2] & 0x10)
    {
      k = special_shot_available((u8) arg1, 3, 1);
    }
    else if (D_800F0FB0[arg2] & 0x80)
    {
      k = special_shot_available((u8) arg1, 4, 1);
    }
    else if (D_800F0FB0[arg2] & 0x40)
    {
      k = special_shot_available((u8) arg1, 5, 1);
    }
    if (k != 0x6A)
    {
      ret = k | 0x80;
    }
    }
  }
  else if ((D_800EC590[arg2] & D_800F0FB0[arg2]) && (D_800E9780[arg1] <= 0xDEA98))
  {
    s16 r;
    s16 *base = D_800F9560;
    u32 t = arg1 * 2;
    do {
      t += (u32)base;
      r = angle_diff(arg0[3], *(s16 *)t);
    } while (0);
    if (r < 0x400)
    {
      ret = 1;
      goto call;
    }
  }
  else if (D_800E961C[arg2] & D_800F77BC[arg2])
  {
    s16 r;
    s16 *base = D_800F9560;
    u32 t = arg1 * 2;
    ret = 2;
    do {
      t += (u32)base;
      r = angle_diff(arg0[3], *(s16 *)t);
    } while (0);
    if (r < 0x400)
    {
      if (D_800E961C[arg2] & D_800F0FB0[arg2])
      {
      call:
        if (opponent_kicker_to_block_find(arg0, (u8) arg1, arg0 + 0x60) == 0)
        {
          ret = 3;
        }
      }
    }
  }
  return ret;
}
