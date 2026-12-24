/* league_table_screen - Runs the League table screen: the player's row blinks and, before a match, the menu offers play the match, save or quit; after the last match it just shows the final table until Cross is pressed. */

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u16 D_800F0E8E;
extern u8 D_800F77AD;
extern u8 D_800F9550;
extern u16 D_800F0FB0;
extern u8 D_800F0FA6;
extern u8 D_800F9AD8[8];
extern u32 D_8010C558[8];
extern char D_8009FC64[];
extern char D_8009FC6C[];
extern char D_8009FC74[];
void cursor_set_row(u16);
void standings_player_row_blink(s32, s32);
void tim_load(s32);
int menu_cursor_updown(u8, u16 *, u16, int);
void music_request_play(u8, s8);
void sfx_play(s32);
void script_start(s32, unsigned int);
void script_stop(void);
void sprite_all_fade_out(s32);
void script_channel_stop(s32);
void sprite_vec_set(s32, s32, void *);
int task_sleep();
void league_table_draw();
int memcard_save_competition();
typedef struct 
{
  s32 a;
  s32 b;
  u16 sel;
  u16 pad;
} Params;
void league_table_screen(s32 arg0)
{
  Params st;
  s32 i;
  s32 k;
  s32 n;
  for (i = 0; i < 8; i++)
  {
    D_800F9AD8[i] = D_8010C558[i];
  }

  for (i = 0; i < 8; i++)
  {
    if (D_800F0E8E == D_8010C558[i])
    {
      break;
    }
  }

  k = i;
  st.a = 0xFFEFC000;
  st.b = (k * 0x18000) - 0x66000;
  tim_load(0x192);
  music_request_play(1, 1);
  D_800F77AD = 2;
  if (arg0 == 1)
  {
    while (1)
    {
      if (D_800F9550 == 0)
      {
        script_start((s32) D_8009FC64, 1);
        goto start;
        retry:
        script_channel_stop(1);

        sprite_all_fade_out(8);
        task_sleep(10);
        memcard_save_competition(5);
        task_sleep(1);
        music_request_play(1, 1);
        task_sleep(4);
        continue;
      }
      script_start((s32) D_8009FC6C, 1);
      start:
      st.sel = 0;

      task_sleep(1);
      sprite_vec_set(0x42, 0, &st);
      i = 0;
      n = k + 0x32;
      goto body;
      sel_nz:
      if (st.sel == 1)
      {
        goto retry;
      }

      D_800F0FA6 = 2;
      goto end;
      loop:
      if (i < 300)
      {
        i++;
      }

      task_sleep(1);
      body:
      standings_player_row_blink(n, i);

      league_table_draw();
      if (menu_cursor_updown(0, &st.sel, 3, 1) == 1)
      {
        cursor_set_row(st.sel);
      }
      if (i < 9)
      {
        goto loop;
      }
      if (!(D_800F0FB0 & 0x40))
      {
        goto loop;
      }
      sfx_play(3);
      if (st.sel != 0)
      {
        goto sel_nz;
      }
      goto end;
    }

  }
  else
  {
    do
    {
      script_start((s32) D_8009FC74, 1);
      task_sleep(1);
      sprite_vec_set(0x42, 0, &st);
      i = 0;
      n = k;
      n = n + 0x32;
    }
    while (0);
    while (standings_player_row_blink(n, i), league_table_draw(), !(D_800F0FB0 & 0x40))
    {
      if (i < 300)
      {
        i++;
      }
      task_sleep(1);
    }

    sfx_play(3);
  }
  end:
  script_stop();

}
