/* team_sfx_fade_to - Makes one of the team-specific sounds, used by special shots, slide to a new loudness over a number of frames. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef struct 
{
  s16 id;
  s16 n;
  s32 pos;
  s32 step;
} Chan;
extern s32 D_8010B2E8;
extern Chan D_8010C300[];
extern Chan D_8010C390[];
volatile short func_800C5784(s32, s32, s32, s16);
void func_8008E684(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 vol;
  s32 cur;
  s16 id;
  vol = ((D_8010B2E8 * arg2) << ((unsigned long) 8)) >> 16;
  if (vol >= 0x80)
  {
    vol = 0x7F;
  }
  if (arg3 == 0)
  {
    arg3 = 1;
  }
  if (arg1 == 0)
  {
    id = D_8010C300[arg0].id;
    if (id < 0x18)
    {
      cur = (D_8010C300[arg0].pos << 4) >> 16;
      func_800C5784(id, cur, vol, arg3);
      D_8010C300[arg0].n = arg3;
      D_8010C300[arg0].step = ((vol - cur) << 12) / arg3;
    }
  }
  else
  {
    id = D_8010C390[arg0].id;
    if (id < 0x18)
    {
      cur = (D_8010C390[arg0].pos << 4) >> 16;
      func_800C5784(id, cur, vol, arg3);
      D_8010C390[arg0].n = arg3;
      D_8010C390[arg0].step = ((vol - cur) << 12) / arg3;
    }
  }
}
