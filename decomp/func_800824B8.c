/* keeper_watch_and_react - Lets the goalkeeper watch the ball for some frames and, the moment he must act, makes him catch, dive one of four ways, or come out. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { u8 pad[2]; u8 a; u8 b; } Thing;

extern u8 D_800ECDF8;
extern u8 D_800F0E96;
extern s32 func_80082AE4(Thing *, u8, u8 *, s32);
extern void func_8008518C(Thing *, u8);
extern void func_80083AA8(Thing *, u8, s32, u8);
extern void func_80084ABC(Thing *, u8);
extern void func_80084C68(Thing *, u8);
extern void func_800149AC(s32);

s32 func_800824B8(Thing *arg0, u8 arg1, u16 arg2)
{
    u16 i;
    s32 r;
    u8 buf[8];

    for (i = 0; i < arg2; i++) {
        if (arg0->a != arg0->b) {
            return 1;
        }
        if (D_800ECDF8 == 1 || D_800F0E96 >= 4) {
            r = func_80082AE4(arg0, arg1, buf, 1);
            if (r != 0) {
                switch (r) {
                case 1:
                    func_8008518C(arg0, arg1);
                    return 1;
                case 2:
                case 3:
                case 4:
                case 5:
                    func_80083AA8(arg0, arg1, r, buf[0]);
                    return 1;
                case 6:
                    func_80084ABC(arg0, arg1);
                    return 1;
                case 7:
                    func_80084C68(arg0, arg1);
                    return 1;
                default:
                    return 1;
                }
            }
        }
        func_800149AC(1);
    }
    return 0;
}
