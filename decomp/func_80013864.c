/* pad_buttons_default_set - Gives both controllers the standard match buttons (square to shoot, cross to pass, circle for the charged kick, and so on) and stops any rumble. */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
extern s16 D_800EC590[];
extern s16 D_800F7C50[];
extern s16 D_800F77C0[];
extern s16 D_800ECDFC[];
extern s16 D_800F77C4[];
extern s16 D_800F7910[];
extern s16 D_800F7D0C[];
extern s16 D_800E961C[];
extern u8 D_800F958E[];
extern u8 D_800E9612[];
void pad_buttons_default_set(void)
{
  s32 i;
  for (i = 0; i < 2; i++)
  {
    D_800F7D0C[i] = 0x80;
    D_800F7910[i] = 0x40;
    D_800F77C4[i] = 0x20;
    D_800ECDFC[i] = 1;
    D_800F77C0[i] = 8;
    D_800F7C50[i] = 0x10;
    D_800EC590[i] = 0x20;
    D_800E961C[i] = 0x40;
    D_800F958E[i] = (D_800E9612[i] = 0);
  }

}
