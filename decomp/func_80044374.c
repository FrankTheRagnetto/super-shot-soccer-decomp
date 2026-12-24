
typedef struct 
{
  char pad0[0xA];
  short fA;
  char pad[0xF4];
} Player;
extern Player D_800F7D28[];
extern unsigned char D_800F0F42;
extern short D_800F9560[];
extern unsigned int D_800E9780[];
int func_8004CB38(int, int);
int func_80044374(int arg0, unsigned char arg1)
{
  int ret;
  short s;
  Player *new_var;
  ret = 0;
  new_var = D_800F7D28;
  s = func_8004CB38((*(new_var + D_800F0F42)).fA, D_800F9560[arg1]);
  if (((unsigned) (s - 0xAB)) < 0x6AA)
  {
    ret = 1;
  }
  else
    if (D_800E9780[arg1] < 0x4840)
  {
    ret = 2;
  }
  return ret;
}
