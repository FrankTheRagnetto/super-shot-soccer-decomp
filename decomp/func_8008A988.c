/* goal_scene_init - When a match loads, prepares the 3D goal-celebration effect: places its 18 pieces, sets its camera view and its light. */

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
extern s8 D_801034E8;
int goal_scene_view_init();
void overlay_light_init();
int goal_scene_coords_init();
void goal_scene_init(void)
{
  goal_scene_coords_init();
  goal_scene_view_init();
  overlay_light_init();
  D_801034E8 = (char) 0;
}
