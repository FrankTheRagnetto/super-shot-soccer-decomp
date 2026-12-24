/* objects_count_and_clear_unused - Would count how many of four match objects (every second one from a start number) are active and then switch off eight objects from another start number; left-over code the shipped game never calls, real purpose unknown. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct Obj {
    u16 unk0;
    u8 pad2[0x100 - 2];
} Obj;
extern Obj D_800F7D28[];
extern s8 D_800F7D10;
extern u8 D_800FB550;
extern u16 D_800E9658;
int player_yellow_card();
int player_red_card();
int task_sleep();
int task_pause();
int task_resume();
int match_scene_play_at_spot();
int match_kill_object_tasks();
int players_load_abilities();
void foul_card_check(u8 arg0, u8 arg1)
{
  int r;
  u16 k;
  D_800FB550 = 0;
  if (D_800F7D10 >= 2)
  {
    if (D_800F7D10 == 2)
    {
      r = player_yellow_card(arg0);
      if (r > 0)
      {
        D_800FB550 = 1;
        switch (r)
        {
          case 1:
            task_sleep(2);
            k = (D_800E9658 & 1) + 0xA;
            task_pause(0xA);
            task_pause(0xB);
            match_scene_play_at_spot(k, arg0, arg1, 0x2D);
            task_resume(0xA);
            task_resume(0xB);
            break;
          default:
            task_sleep(2);
            task_pause(0xA);
            task_pause(0xB);
            match_scene_play_at_spot(0xE, arg0, arg1, 0x2D);
            task_resume(0xA);
            task_resume(0xB);
            break;
        }
        goto done;
      }
      task_sleep(2);
    }
    else if (player_red_card(arg0) > 0)
    {
      D_800FB550 = 1;
      task_sleep(2);
      match_scene_play_at_spot((D_800E9658 & 1) | 0xC, arg0, arg1, 0x2D);
    done:
      task_sleep(1);
    }
    else
    {
      task_sleep(2);
    }
    match_kill_object_tasks();
    players_load_abilities();
  }
  else
  {
    task_sleep(2);
  }
  D_800F7D10 = 0;
}

u8 objects_count_and_clear_unused(u8 arg0, u8 arg1)
{
  u8 r;
  u8 i;
  r = 0;
  if (D_800F7D28[arg0].unk0 & 0x8000)
  {
    r = 0x11;
  }
  if (D_800F7D28[arg0 + 2].unk0 & 0x8000)
  {
    r = 1;
  }
  if (D_800F7D28[arg0 + 4].unk0 & 0x8000)
  {
    r++;
  }
  if (D_800F7D28[arg0 + 6].unk0 & 0x8000)
  {
    r++;
  }
  for (i = 0; i < 8; i++)
  {
    D_800F7D28[arg1 + i].unk0 = 0;
  }
  return r;
}
