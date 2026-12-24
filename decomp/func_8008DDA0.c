/* sound_pause_all - When the game is paused, silences every playing sound and stops the background-sound job. */

typedef short s16;
typedef int s32;
typedef struct Voice
{
  s16 voice;
  s16 unk2;
  s32 vol;
  s32 unk8;
} Voice;
extern Voice D_8010C300[12];
extern Voice D_8010C390[12];
extern Voice D_8010C428[8];
extern void task_pause(int);
extern int SsUtAutoVol(int, s16, int, int);
extern int SsUtKeyOff(int);
void sound_pause_all(void)
{
  Voice *p;
  int i;
  s16 v;
  task_pause(8);
  p = D_8010C428;
  for (i = 0; i < 8; i++, p++)
  {
    v = p->vol >> 12;
    if (p->voice < 0x18)
    {
      SsUtAutoVol(p->voice, v, 0, 1);
    }
  }

  for (i = 0; i < 12; i++)
  {
    v = D_8010C300[i].vol >> 12;
    if (D_8010C300[i].voice < 0x18)
    {
      if (SsUtAutoVol(D_8010C300[i].voice, v, 0, 1))
      {
        SsUtKeyOff(D_8010C300[i].voice);
        D_8010C300[i].voice = 0xFF;
        D_8010C300[i].unk2 = 0;
        D_8010C300[i].unk8 = 0;
        D_8010C300[i].vol = 0;
      }
    }
  }

  for (i = 0; i < 12; i++)
  {
    v = D_8010C390[i].vol >> 12;
    if (D_8010C390[i].voice < 0x18)
    {
      if (SsUtAutoVol(D_8010C390[i].voice, v, 0, 1))
      {
        SsUtKeyOff(D_8010C390[i].voice);
        D_8010C390[i].voice = 0xFF;
        D_8010C390[i].unk2 = 0;
        D_8010C390[i].unk8 = 0;
        D_8010C390[i].vol = 0;
      }
    }
  }

}
