/* pause_menu_run - Runs the pause menu during a match: Continue, team settings (formation and style), camera, or Quit, moving with the d-pad and choosing with Cross, Start or Triangle closing it. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
extern u8 D_800FC1D8;
extern u16 D_800F0FB0[];
extern char D_800988AC[];
extern char D_800988BE[];
extern char D_800989A6[];
extern char D_800989CA[];
extern char D_800989EE[];
extern char D_80098A12[];
extern char D_80098A36[];
int func_80093F7C();
int func_8008DFF0();
int func_800149AC();
int func_80094164();
int func_8008A2F4();
int func_80088F10();
int func_800890BC();
int func_800892B0();
int func_800942A8();
int func_80093FAC();
void func_80088C80(void)
{
  u16 sp10;
  s32 loop;
  if (D_800FC1D8 == 0)
  {
    func_80093F7C(D_800988AC, 0);
  }
  else
  {
    func_80093F7C(D_800988BE, 0);
  }
  func_8008DFF0(3);
  func_800149AC(1);
  func_80094164(1, D_800989A6);
  func_800149AC(8);
  sp10 = 0;
  loop = 1;
  do
  {
    if (D_800F0FB0[D_800FC1D8] & 0x810)
    {
      loop = 0;
    }
    if (func_8008A2F4(D_800FC1D8, &sp10, 4, 1) == 1)
    {
      switch (sp10)
      {
        case 0:
          func_80094164(1, D_800989A6);
          break;
        case 1:
          func_80094164(1, D_800989CA);
          break;
        case 2:
          func_80094164(1, D_800989EE);
          break;
        case 3:
          func_80094164(1, D_80098A12);
          break;
      }
      func_800149AC(4);
    }
    if (D_800F0FB0[D_800FC1D8] & 0x40)
    {
      func_8008DFF0(3);
      switch (sp10)
      {
        case 0:
          loop = 0;
          break;
        case 1:
          func_80088F10();
          break;
        case 2:
          func_800890BC();
          break;
        case 3:
          func_800892B0();
          break;
      }
      func_800149AC(1);
    }
    func_800149AC(1);
  } while (loop != 0);
  func_8008DFF0(4);
  func_800942A8(1);
  func_800942A8(2);
  func_80094164(0, D_80098A36);
  while (func_80093FAC() == 1)
  {
    func_800149AC(1);
  }
}
