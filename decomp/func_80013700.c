/* frame_buffers_reset - Sets up the two sets of drawing lists and drawing memory the game alternates between frame by frame, then empties the free memory and resets the 3D camera. */

typedef int s32;
typedef struct 
{
  s32 type;
  void *buf;
  s32 pad[3];
} T20;
typedef struct 
{
  char b[0x20];
} B20;
typedef struct 
{
  char b[0x2000];
} B2000;
typedef struct 
{
  char b[8];
} B8;
extern T20 D_800ECDD0[];
extern T20 D_800ECE48[];
extern T20 D_800F78E0[];
extern B20 D_800ECE00[];
extern B2000 D_800ECE78[];
extern B8 D_800F7C20[];
void heap_reset(void);
void camera_init_projection(void);
void frame_buffers_reset(void)
{
  s32 i;
  s32 one = 1;
  s32 eleven = 0xB;
  B20 *pa = D_800ECE00;
  B2000 *pb = D_800ECE78;
  B8 *pc = D_800F7C20;
  for (i = 0; i < 2; i++)
  {
    D_800F78E0[i].type = one;
    D_800ECDD0[i].buf = pa++;
    D_800ECE48[i].buf = pb++;
    D_800F78E0[i].type = one;
    D_800ECE48[i].type = eleven;
    D_800F78E0[i].buf = pc++;
    D_800ECDD0[i].type = 3;
  }

  heap_reset();
  camera_init_projection();
}
