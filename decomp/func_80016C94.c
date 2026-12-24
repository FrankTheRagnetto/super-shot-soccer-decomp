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
void func_80015B0C(u16);
void func_80015ED8(s32, s32);
void func_80074B04(s32);
int func_8008A2F4(u8, u16 *, u16, int);
void func_8008CFA8(u8, s8);
void func_8008DFF0(s32);
void func_80093F7C(s32, unsigned int);
void func_800941A0(void);
void func_800941E0(s32);
void func_800942A8(s32);
void func_80096438(s32, s32, void *);
int func_800149AC();
void func_80016AB0();
int func_80017B5C();
typedef struct 
{
  s32 a;
  s32 b;
  u16 sel;
  u16 pad;
} Params;
void func_80016C94(s32 arg0)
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
  func_80074B04(0x192);
  func_8008CFA8(1, 1);
  D_800F77AD = 2;
  if (arg0 == 1)
  {
    while (1)
    {
      if (D_800F9550 == 0)
      {
        func_80093F7C((s32) D_8009FC64, 1);
        goto start;
        retry:
        func_800942A8(1);

        func_800941E0(8);
        func_800149AC(10);
        func_80017B5C(5);
        func_800149AC(1);
        func_8008CFA8(1, 1);
        func_800149AC(4);
        continue;
      }
      func_80093F7C((s32) D_8009FC6C, 1);
      start:
      st.sel = 0;

      func_800149AC(1);
      func_80096438(0x42, 0, &st);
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

      func_800149AC(1);
      body:
      func_80015ED8(n, i);

      func_80016AB0();
      if (func_8008A2F4(0, &st.sel, 3, 1) == 1)
      {
        func_80015B0C(st.sel);
      }
      if (i < 9)
      {
        goto loop;
      }
      if (!(D_800F0FB0 & 0x40))
      {
        goto loop;
      }
      func_8008DFF0(3);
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
      func_80093F7C((s32) D_8009FC74, 1);
      func_800149AC(1);
      func_80096438(0x42, 0, &st);
      i = 0;
      n = k;
      n = n + 0x32;
    }
    while (0);
    while (func_80015ED8(n, i), func_80016AB0(), !(D_800F0FB0 & 0x40))
    {
      if (i < 300)
      {
        i++;
      }
      func_800149AC(1);
    }

    func_8008DFF0(3);
  }
  end:
  func_800941A0();

}
