/* sound_system_init - Starts the sound system at power-on and marks every sound bank as not loaded. */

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
extern s8 D_80109250;
extern s8 D_80109251;
extern s8 D_8010A2B8;
extern s8 D_8010B2C0;
extern s8 D_8010C2F0;
extern s32 D_8010C488;
int SsInit();
int SsSetTableSize();
void SsSetTickMode();
int SsUtSetReverbType();
int SpuClearReverbWorkArea();
void sound_system_init(void)
{
  SsInit();
  SsSetTableSize(&D_8010C488, 1, 1);
  SpuClearReverbWorkArea(4);
  SsUtSetReverbType(4);
  SsSetTickMode(1);
  D_80109251 = 0;
  D_80109250 = 0;
  D_8010B2C0 = 0;
  D_8010A2B8 = 0;
  D_8010C2F0 = 0;
}
