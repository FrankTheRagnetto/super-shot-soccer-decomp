/* intercept_heading_get - Works out which way a player should run to meet the ball carrier, by following step by step where the carrier will be while the player speeds up toward him; if the carrier is almost still he aims at the ball. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x18 - 6];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x30 - 0x20];
    s32 unk30;
    u8 pad34[0x100 - 0x34];
} Obj;
extern Obj D_800F7D28[];
extern s32 D_800FC3D4;
extern s32 D_800FC3D8;
int rsin();
int rcos_v3();
int func_80075D48();
int func_8004B5D0();
void func_8004F280(Obj *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u16 arg6)
{
  s32 spd;
  s32 sn;
  s32 cs;
  s32 ox;
  s32 oz;
  s32 total;
  s32 dx;
  s32 dz;
  u16 i;
  spd = D_800F7D28[arg1].unk30;
  if (spd < 0x1000)
  {
    D_800FC3D4 = D_800F7D28[23].unk18;
    D_800FC3D8 = D_800F7D28[23].unk1C;
  }
  else
  {
    D_800FC3D4 = D_800F7D28[arg1].unk18;
    D_800FC3D8 = D_800F7D28[arg1].unk1C;
    sn = rsin(D_800F7D28[arg1].unk4);
    cs = rcos_v3(D_800F7D28[arg1].unk4);
    D_800FC3D4 -= func_80075D48(sn, arg5);
    D_800FC3D8 -= func_80075D48(cs, arg5);
    sn = func_80075D48(sn, spd);
    cs = func_80075D48(cs, spd);
    ox = arg0->unk18;
    oz = arg0->unk1C;
    if (arg3 < 0)
    {
      arg3 = 0;
    }
    if (arg4 < arg2)
    {
      arg4 = arg2;
    }
    total = 0x28F5C;
    i = 0;
    while (i < arg6)
    {
      dx = (D_800FC3D4 - ox) >> 12;
      dz = (D_800FC3D8 - oz) >> 12;
      if ((u32) ((dx * dx) + (dz * dz)) < (u32) ((total >> 12) * (total >> 12)))
      {
        break;
      }
      spd = arg2 + arg3;
      if (arg4 < spd)
      {
        if (arg3 < (spd - arg4))
        {
          if (arg3 > 0)
          {
            spd -= arg3 * 2;
          }
        }
        else
        {
          spd = arg4;
        }
      }
      else if (spd < 0)
      {
        arg3 = 0;
        spd = 0;
      }
      arg2 = spd;
      total += arg2;
      D_800FC3D4 -= sn;
      D_800FC3D8 -= cs;
      i++;
    }
  }
  func_8004B5D0(arg0, D_800FC3D4, D_800FC3D8);
}
