/* special_fx_31_run - Plays the on-screen effect of the goalkeeper special kind 31 (Germany's and Saudi Arabia's keeper move, probably 'Berlin Wall' / 'Efreeti Save'): a rising 3D shape, and when the keeper catches the ball a burst in front of the goal with glowing rings and the team sound. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  u16 flags;
  u8 a;
  u8 b;
  u8 c;
  u8 d;
} S8;
extern S8 D_800D3CFC[];
extern u16 D_800F9594;
extern u8 D_800FC420[];
extern u8 D_800FF630[];
extern u8 D_80102840;
extern u8 D_80102841;
int func_800149AC();
int func_8005147C();
int func_800586DC();
int func_8005982C();
int func_8005994C();
int func_8005FBD4();
void func_80065D38();
int func_80065D94();
int func_8006D9B4();
int func_8006D9BC();
int func_80071CBC();
int func_80071F1C();
int func_8008E434();
int func_800A0F88();
void func_80058858(s32 arg0, u16 arg1, u8 arg2, u8 arg3)
{
  S8 s;
  s16 t;
  u8 *p;
  s32 u;
  s32 r;
  u8 *q;
  s = D_800D3CFC[arg3];
  t = 0;
  if (D_800F9594 == 10)
  {
    p = D_800FC420;
    func_800A0F88(p, 0, 0x7C4);
    *(((u8 *) p) + 0x7C2) = 1;
    q = &D_80102840;
  }
  else
    if (D_800F9594 == 11)
  {
    p = D_800FF630;
    func_800A0F88(p, 0, 0x7C4);
    *(((u8 *) p) + 0x7C2) = 2;
    q = &D_80102841;
  }
  else
  {
    *(((u8 *) p) + 0x7C2) = 100;
    q = 0;
  }
  *(((u8 *) p) + 0xE) = arg2;
  *(((u8 *) p) + 0x5AB) = arg2;
  *(((u8 *) p) + 0x7BE) = arg2;
  func_800586DC(p, &s, arg1, *(((u8 *) p) + 0x7C2));
  while (1)
  {
    if (s.flags & 1)
    {
      if (func_8005FBD4(p, s.a, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFE;
      }
    }
    if ((q != 0) && ((*q) != 0))
    {
      func_8006D9B4(((u8 *) p) + 0x5AC, s.c, 0);
      func_80065D38(((u8 *) p) + 0x10, s.b);
      s.flags |= 4;
      if ((*(((u8 *) p) + 0x7C2)) == 1)
      {
        func_8008E434(*((u16 *) arg0), 0, 0x200, 0x200, 0);
      }
      else
      {
        func_8008E434(*((u16 *) arg0), 1, 0x200, 0x200, 0);
      }
      *q = 0;
    }
    if (s.flags & 4)
    {
      if (func_8006D9BC(((u8 *) p) + 0x5AC, s.c, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFB;
      }
    }
    if (s.flags & 2)
    {
      if (func_80065D94(((u8 *) p) + 0x10, s.b, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFD;
      }
    }
    r = func_80071CBC(arg0, u, &t, *((u16 *) (((u8 *) p) + 0x7C0)), *(((u8 *) p) + 0x7C2));
    if ((s.flags == 0) && (r & 1))
    {
      break;
    }
    func_8005994C(*((u16 *) (((u8 *) p) + 0x7C0)), *(((u8 *) p) + 0x7C2));
    func_800149AC(1);
    func_8005982C(((u8 *) p) + 0x7C0, *(((u8 *) p) + 0x7C2));
  }

  func_80071F1C(u, *(((u8 *) p) + 0x7C2));
  func_8005147C(*(((u8 *) p) + 0x7C2));
}
