/* team0_tactics_default - Gives team 0 its club's default formation and style from the club table and resets its attitude to neutral. */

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
extern s32 D_800DD7F4;
extern u16 D_800E971C;
extern u8 D_800F77AE;
extern u8 D_800F77B0;
extern u8 D_800F7C5E;
extern u8 D_80104770;
void team0_tactics_default(void)
{
  char *new_var;
  D_80104770 = 6;
  D_800F77B0 = 0;
  new_var = (char *) (&D_800DD7F4);
  D_800F77AE = *((typeof(D_800DD7F4) *) ((char *) ((typeof(D_800DD7F4) *) (new_var + (D_800E971C * 2)))));
  D_800F7C5E = *((u8 *) (((char *) ((typeof(D_800DD7F4) *) (((char *) (&D_800DD7F4)) + (D_800E971C * 2)))) + 1));
}
