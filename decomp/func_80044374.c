/* tackle_side_or_reach_check_unused - Would tell whether a player stands to the side of the ball carrier (1), or failing that is within tackling reach of the ball (2), else 0; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */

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
int angle_diff(int, int);
int tackle_side_or_reach_check_unused(int arg0, unsigned char arg1)
{
  int ret;
  short s;
  Player *new_var;
  ret = 0;
  new_var = D_800F7D28;
  s = angle_diff((*(new_var + D_800F0F42)).fA, D_800F9560[arg1]);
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
