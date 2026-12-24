/* player_head_reload - When a player on the pitch changes (substitution) puts the new player's head model in place, and empties the replay recorder so no replay shows the wrong head. */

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
extern u32 D_800FBE48;
void player_head_reload(s32 arg0, s32 arg1, u32 arg2)
{
  int new_var;
  new_var = arg1 & 0xFFFF;
  archive_read_entry((arg0 + 0xD1) & 0xFFFF, D_800FBE48, 0x1800);
  mem_copy(D_800FBE48, arg2, 0x1194U);
  model_link_slot(arg2, new_var);
  replay_buffer_reset();
}
