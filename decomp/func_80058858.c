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
int task_sleep();
int special_fx_end();
int special_fx_31_setup();
int fx_timer_tick();
int special_fx_frame_set();
int shotfx_rising_model_draw();
void shotfx_ring_duration_fit();
int shotfx_ring_aura_draw();
int shotfx_goal_fx_start();
int fx31_catch_burst_draw();
int fx_sound_script_step();
int fx_sounds_stop_mask();
int team_sfx_play();
int memset();
void special_fx_31_run(s32 arg0, u16 arg1, u8 arg2, u8 arg3)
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
    memset(p, 0, 0x7C4);
    *(((u8 *) p) + 0x7C2) = 1;
    q = &D_80102840;
  }
  else
    if (D_800F9594 == 11)
  {
    p = D_800FF630;
    memset(p, 0, 0x7C4);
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
  special_fx_31_setup(p, &s, arg1, *(((u8 *) p) + 0x7C2));
  while (1)
  {
    if (s.flags & 1)
    {
      if (shotfx_rising_model_draw(p, s.a, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFE;
      }
    }
    if ((q != 0) && ((*q) != 0))
    {
      shotfx_goal_fx_start(((u8 *) p) + 0x5AC, s.c, 0);
      shotfx_ring_duration_fit(((u8 *) p) + 0x10, s.b);
      s.flags |= 4;
      if ((*(((u8 *) p) + 0x7C2)) == 1)
      {
        team_sfx_play(*((u16 *) arg0), 0, 0x200, 0x200, 0);
      }
      else
      {
        team_sfx_play(*((u16 *) arg0), 1, 0x200, 0x200, 0);
      }
      *q = 0;
    }
    if (s.flags & 4)
    {
      if (fx31_catch_burst_draw(((u8 *) p) + 0x5AC, s.c, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFB;
      }
    }
    if (s.flags & 2)
    {
      if (shotfx_ring_aura_draw(((u8 *) p) + 0x10, s.b, *(((u8 *) p) + 0x7C2)))
      {
        s.flags &= 0xFFFD;
      }
    }
    r = fx_sound_script_step(arg0, u, &t, *((u16 *) (((u8 *) p) + 0x7C0)), *(((u8 *) p) + 0x7C2));
    if ((s.flags == 0) && (r & 1))
    {
      break;
    }
    special_fx_frame_set(*((u16 *) (((u8 *) p) + 0x7C0)), *(((u8 *) p) + 0x7C2));
    task_sleep(1);
    fx_timer_tick(((u8 *) p) + 0x7C0, *(((u8 *) p) + 0x7C2));
  }

  fx_sounds_stop_mask(u, *(((u8 *) p) + 0x7C2));
  special_fx_end(*(((u8 *) p) + 0x7C2));
}
