/* pad_vibration_update - Every frame updates the rumble of both controllers: counts down the short buzz and the strong shake started by tackles and hard knocks, and sends them to the pad only if vibration is ON in the Options. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800D06D4[];
extern u8 D_800E9612[];
extern u8 D_800F0EA0[][0x22];
extern u8 D_800F77B4[][3];
extern s32 D_800F7C40[];
extern s8 D_800F7C56[];
extern u8 D_800F958E[];
int func_800C06F8();
int func_800C0628();
void func_800C0318();
int func_800C0358();
void func_80013BB4(void)
{
  u8 (*new_var)[][3];
  s32 i;
  s32 state;
  s32 port;
  for (i = 0; i < 2; i++)
  {
    if (D_800F0EA0[i][0] == 0)
    {
      port = i << 4;
      D_800F7C40[i] = func_800C06F8(port, 2, 0);
      if (D_800F958E[i] != 0)
      {
        D_800F958E[i]--;
      }
      if (D_800E9612[i] != 0)
      {
        D_800E9612[i]--;
        if (1)
        {
        }
      }
      if ((D_800F7C40[i] != 0) && (D_800F7C56[i] == 1))
      {
        if (D_800F958E[i] != 0)
        {
          D_800F77B4[i][0] = 1;
        }
        else
        {
          D_800F77B4[i][0] = 0;
        }
        if (D_800E9612[i] != 0)
        {
          D_800F77B4[i][1] = 0xFF;
        }
        else
        {
          D_800F77B4[i][1] = 0;
        }
      }
      state = func_800C0628(port);
      if (state != 0)
      {
        if (state == 1)
        {
          D_800F77B4[i][2] = 0;
        }
        if (D_800F77B4[i][2] == 0)
        {
          new_var = &D_800F77B4;
          func_800C0318(port, (*new_var)[i], 2);
          if (state == 2)
          {
            D_800F77B4[i][2] = 1;
          }
          else
            if ((state == 6) && (func_800C0358(port, D_800D06D4) != 0))
          {
            D_800F77B4[i][2] = 1;
          }
        }
      }
    }
  }

}
