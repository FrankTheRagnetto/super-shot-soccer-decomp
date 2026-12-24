/* fx_sound_script_step - Each frame checks the sound list of a special-shot effect, starts or stops the sounds whose moment has come, and says when the list is finished. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Ent {
    u16 id;
    u16 idx;
} Ent;
typedef struct Cue {
    u16 start;
    u16 len;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad9;
} Cue;
extern Cue D_800D8324[];
int fatal_error();
int team_sfx_play();
int team_sfx_fade_to();
int team_sfx_stop();
u8 fx_sound_script_step(Ent *arg0, int arg1, u16 *arg2, u16 arg3, u8 arg4)
{
  u8 ok;
  int side;
  u8 i;
  Cue *t;
  if (arg4 == 1)
  {
    side = 0;
  }
  else if (arg4 == 2)
  {
    side = 1;
  }
  else
  {
  ret1:
    return 1;
  }
  ok = 1;
  i = 0;
  goto test;
loop:
  {
    if (arg0->idx > 0x116)
    {
      fatal_error(0x49, 0xB);
    }
    t = &D_800D8324[arg0->idx];
    if ((t->unk8 == 1) && (t->len == 0))
    {
      fatal_error(0x49, 0xC);
    }
    if (arg3 == t->start)
    {
      if (t->unk6 != 0)
      {
        if (!((*arg2 >> i) & 1))
        {
          team_sfx_play(arg0->id, side, 0, t->unk4, t->unk6);
          *arg2 |= 1 << i;
        }
      }
      else
      {
        if (!((*arg2 >> i) & 1))
        {
          team_sfx_play(arg0->id, side, t->unk4, t->unk4, 0);
          *arg2 |= 1 << i;
        }
      }
      ok = 0;
    }
    else if ((arg3 == (t->start + t->len)) && (t->unk8 == 1))
    {
      if (t->unk7 != 0)
      {
        team_sfx_fade_to(arg0->id, side, 0, t->unk7);
      }
      else
      {
        team_sfx_stop(arg0->id, side);
      }
      ok = 0;
    }
    else
    {
      if (((arg3 < t->start) && (t->start != 0xFFFF)) || ((arg3 < (t->start + t->len)) && (t->start != 0xFFFF) && (t->unk8 == 1)))
      {
        ok = 0;
      }
    }
  }
  i++;
  arg0++;
test:
  if (arg0->id != 0xFFFF)
    goto loop;
  if (ok)
  {
    goto ret1;
  }
  return 0;
}
