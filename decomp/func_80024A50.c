/* objects_count_and_clear_unused - Would count how many of four match objects (every second one from a start number) are active and then switch off eight objects from another start number; left-over code the shipped game never calls, real purpose unknown. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj {
    u16 unk0;
    u8 pad2[0x100 - 2];
} Obj;
extern Obj D_800F7D28[];
extern s8 D_800F7D10;
extern u8 D_800FB550;
extern u16 D_800E9658;
int func_8001A130();
int func_8001A288();
int func_800149AC();
int func_80014758();
int func_80014728();
int func_800926E0();
int func_8002E844();
int func_8002E56C();
void func_800248A8(u8 arg0, u8 arg1)
{
  int r;
  u16 k;
  D_800FB550 = 0;
  if (D_800F7D10 >= 2)
  {
    if (D_800F7D10 == 2)
    {
      r = func_8001A130(arg0);
      if (r > 0)
      {
        D_800FB550 = 1;
        switch (r)
        {
          case 1:
            func_800149AC(2);
            k = (D_800E9658 & 1) + 0xA;
            func_80014758(0xA);
            func_80014758(0xB);
            func_800926E0(k, arg0, arg1, 0x2D);
            func_80014728(0xA);
            func_80014728(0xB);
            break;
          default:
            func_800149AC(2);
            func_80014758(0xA);
            func_80014758(0xB);
            func_800926E0(0xE, arg0, arg1, 0x2D);
            func_80014728(0xA);
            func_80014728(0xB);
            break;
        }
        goto done;
      }
      func_800149AC(2);
    }
    else if (func_8001A288(arg0) > 0)
    {
      D_800FB550 = 1;
      func_800149AC(2);
      func_800926E0((D_800E9658 & 1) | 0xC, arg0, arg1, 0x2D);
    done:
      func_800149AC(1);
    }
    else
    {
      func_800149AC(2);
    }
    func_8002E844();
    func_8002E56C();
  }
  else
  {
    func_800149AC(2);
  }
  D_800F7D10 = 0;
}

u8 func_80024A50(u8 arg0, u8 arg1)
{
  u8 r;
  u8 i;
  r = 0;
  if (D_800F7D28[arg0].unk0 & 0x8000)
  {
    r = 0x11;
  }
  if (D_800F7D28[arg0 + 2].unk0 & 0x8000)
  {
    r = 1;
  }
  if (D_800F7D28[arg0 + 4].unk0 & 0x8000)
  {
    r++;
  }
  if (D_800F7D28[arg0 + 6].unk0 & 0x8000)
  {
    r++;
  }
  for (i = 0; i < 8; i++)
  {
    D_800F7D28[arg1 + i].unk0 = 0;
  }
  return r;
}
