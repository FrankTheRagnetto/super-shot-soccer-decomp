/* model_draw_all - Draws every piece of a 3D model, sending each group of polygons to the drawing routine for its kind; used for the pitch, stadium, flags, shadows and special-shot effects. */

typedef void (*PrimFn)();
extern PrimFn D_800D0960[];
void model_draw_all(int arg0, int arg1, int *arg2, int arg3)
{
  int *p;
  int *verts;
  int n;
  int i;
  int new_var;
  int j;
  int cnt;
  int *q;
  int type;
  p = arg2;
  p = p + 2;
  new_var = arg3;
  type = (n = *(p++));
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
        D_800D0960[type](q, arg0, new_var, arg1, 0, 0, 0, 1);
      }
      else
      {
        D_800D0960[type](q, verts, arg0, new_var, arg1, 0, 0, 0, 1);
      }
      p++;
    }

  }

}
