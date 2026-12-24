/* model_draw_all_parts_unused - Would draw every polygon group of a whole 3D model with the game's fast hand-written 3D routine; left-over code the shipped game never calls. */

void func_80076070(int *, int, int, int);
void func_8007614C(int *, int, int, int);
void func_8001BFD0(int arg0, int arg1, int *arg2, int arg3)
{
  int *p;
  int n;
  int i;
  int new_var;
  int j;
  int cnt;
  int *q;
  p = arg2;
  p = p + 3;
  new_var = arg3;
  n = *(p++);
  for (i = 0; i < n; i++)
  {
    cnt = *(p++);
    for (j = 0; j < cnt; j++)
    {
      q = &arg2[(*p) >> 2];
      if (!((*q) & 0x10000))
      {
        q = &arg2[(*p) >> 2];
        func_80076070(q, arg0, new_var, arg1);
      }
      else
      {
        func_8007614C(q, arg0, new_var, arg1);
      }
      p++;
    }

  }

}
