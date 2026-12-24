/* match_event_listen_stop - At the end of each period stops listening to match events and frees any player locked for a pass or set piece. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
extern s8 D_800E9665;
extern u8 D_800ECDF8;
extern s8 D_800FB585;
extern u8 D_8010284C;
void marked_players_release();
void match_event_listen_stop(void)
{
  int new_var;
  int new_var2;
  D_800ECDF8 = 0;
  D_8010284C = 0;
  new_var2 = 0;
  D_800FB585 = new_var2;
  new_var = 0;
 { }
  marked_players_release();
  D_800E9665 = new_var;
}
