/* ai_first_time_shot_wait - While a kicked ball is flying to a computer player, keeps him turned toward the goal he attacks until it arrives and, as soon as a shot is possible, sets up a first-time shot. (name and description are a best reading, not yet confirmed) */

typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef struct 
{
  u8 pad0[2];
  u8 unk2;
  u8 pad3;
  s16 unk4;
  s16 unk6;
  u8 pad8[0xC0 - 8];
  u8 unkC0;
  u8 unkC1;
} Obj;
extern u8 D_800F9494;
void func_8003DC1C(void);
void func_80038784(Obj *, u8, s32);
s32 func_8003CC98(Obj *, u8, u8 *);
s16 func_8004B834(Obj *, u8);
void func_800149AC(s32);
void func_80042120(Obj *, u8, s32);
void func_8002E9C0(void (*)(void), Obj *, u8);
void func_8004871C(Obj *arg0, u8 arg1)
{
  u8 sp[2];
  s32 i;
  u8 n;
  func_80038784(arg0, arg1, 8);
  i = 0;
  n = D_800F9494 + 5;
 do { goto cond; body: arg0->unk4 = (arg0->unk6 = func_8004B834(arg0, arg1)); func_800149AC(1); i++; cond: if (i < n) { if (func_8003CC98(arg0, arg1, sp) != 0) { goto body; } arg0->unkC0 = sp[0]; arg0->unkC1 = sp[1]; func_80042120(arg0, arg1, 1); arg0->unk2 = 0x1C; func_8002E9C0(func_8003DC1C, arg0, arg1); } } while (0);
}
