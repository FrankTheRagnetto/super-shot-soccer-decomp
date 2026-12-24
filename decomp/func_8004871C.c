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
void first_time_shot_move_run(void);
void run_to_ball_arrival_spot(Obj *, u8, s32);
s32 first_time_shot_move_find(Obj *, u8, u8 *);
s16 angle_from_attacked_goal(Obj *, u8);
void task_sleep(s32);
void ai_first_time_shot_aim(Obj *, u8, s32);
void player_task_start(void (*)(void), Obj *, u8);
void ai_first_time_shot_wait(Obj *arg0, u8 arg1)
{
  u8 sp[2];
  s32 i;
  u8 n;
  run_to_ball_arrival_spot(arg0, arg1, 8);
  i = 0;
  n = D_800F9494 + 5;
 do { goto cond; body: arg0->unk4 = (arg0->unk6 = angle_from_attacked_goal(arg0, arg1)); task_sleep(1); i++; cond: if (i < n) { if (first_time_shot_move_find(arg0, arg1, sp) != 0) { goto body; } arg0->unkC0 = sp[0]; arg0->unkC1 = sp[1]; ai_first_time_shot_aim(arg0, arg1, 1); arg0->unk2 = 0x1C; player_task_start(first_time_shot_move_run, arg0, arg1); } } while (0);
}
