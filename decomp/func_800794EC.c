
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef struct 
{
  s8 a;
  s8 b;
  s8 c;
  s8 d;
  s32 e;
} E;
extern E D_800FA338[][20];
s8 func_800794EC(u8 arg0)
{
  s32 team = 0;
  E *p;
  if (arg0 >= 0xB)
  {
    team = 1;
    arg0 -= 0xB;
  }
  p = D_800FA338[0];
  p = (E *) (((char *) p) - (-((arg0 * 8) + (team * 0xA0))));
  return p->d;
}
