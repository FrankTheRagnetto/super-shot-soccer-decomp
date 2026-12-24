/* ai_count_blockers_toward - Counts how many opponents stand between a computer player and the team-mate he wants to pass to. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern u16 pass_target_find(s32, u8, s16);
extern s32 SquareRoot0_v3(s32);
extern s32 angle_diff(s16, s16);

u16 ai_count_blockers_toward(s32 arg0, u8 arg1, s16 arg2, u8 *arg3)
{
    u16 obj;
    u16 i;
    u16 count;
    s32 d;
    s32 end;
    u16 start;

    obj = pass_target_find(arg0, arg1, arg2);
    count = 0;
    if (obj < 0x17) {
        start = 1;
        if (arg1 < 0xB) {
            start = 0xC;
        }
        d = SquareRoot0_v3(D_800E9780[obj]) + 0x88;
        d = d * d;
        for (i = start; i < start + 10; i++) {
            if (D_800E9780[i] < d) {
                if ((s16)angle_diff(D_800F9560[obj], D_800F9560[i]) < 0xE3) {
                    count++;
                }
            }
        }
    }
    *arg3 = count;
    return obj;
}
