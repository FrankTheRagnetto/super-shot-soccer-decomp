/* exe_load_from_disc - Finds a program file on the disc and reads its header and then its code into memory, retrying up to 10 times. */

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
s32 CdControl_v4(s32, u8 *, s32 *);
s32 CdPosToInt(u8 *);
s32 CdSearchFile_v4(u8 *, s32 (*)());
extern void *D_80104778;
int cd_read_blocking();
int CdIntToPos();
int CdControlB();
s32 exe_load_from_disc(s32 (*arg0)())
{
    u8 file[24];
    s32 i;

    D_80104778 = (void *) 0x801F4C00;
    for (i = 0; i < 10; i++) {
        if (CdSearchFile_v4(file, arg0) == 0) continue;
        CdControl_v4(2, file, 0);
        if (cd_read_blocking(0x800, 0x801F4C00, 0x80) != 0) continue;
        CdIntToPos(CdPosToInt(file) + 1, file);
        CdControlB(2, file, 0);
        if (cd_read_blocking(((s32 *) D_80104778)[7], ((s32 *) D_80104778)[6], 0x80) == 0) {
            return 0;
        }
    }
    return 0;
}
