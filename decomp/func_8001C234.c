/* model_draw_all_alt - Draws every piece of a 3D model like the normal routine but with a second set of drawing routines; used only by one special-shot effect. (name and description are a best reading, not yet confirmed) */

typedef void (*PrimFn)();
extern PrimFn D_800D09A0[];
void model_draw_all_alt(int arg0, int arg1, int *arg2, int arg3)
{
  int *p;
  int *verts;
  int n;
  int new_var2;
  int i;
  int new_var;
  int j;
  int cnt;
  int *q;
  int type;
  p = arg2;
  p = p + 2;
  new_var2 = *(p++);
  new_var = arg3;
  type = new_var2;
  n = *(p++);
  verts = &arg2[type >> 2];
  for (i = 0; i < n; i++)
  {
    cnt = *(p++);
    for (j = 0; j < cnt; j++)
    {
      q = &arg2[(*p) >> 2];
      type = ((short *) q)[1];
      type &= 0xF;
      if (type < 8)
      {
        D_800D09A0[type](q, arg0, new_var, arg1, 0, 0, 0, 1);
      }
      else
      {
        D_800D09A0[type](q, verts, arg0, new_var, arg1, 0, 0, 0, 1);
      }
      p++;
    }

  }

}
