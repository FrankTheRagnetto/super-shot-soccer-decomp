/* archive_offset_to_cdpos - Turns a byte position inside the archive into the disc's minute/second/sector address. */
typedef unsigned char u8;
typedef int s32;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern s32 D_80104FB0;
void SystemError(s32, s32);
u8 func_80075964(s32);

void func_8008CD70(Pair arg0, u8 *arg2) {
    s32 sec;
    s32 min;
    s32 frm;

    frm = D_80104FB0 + arg0.a / 2048;
    sec = frm / 75;
    frm = frm % 75;
    min = sec / 60;
    sec = sec % 60;
    if (min >= 100) {
        SystemError(0x43, 0);
    }
    arg2[0] = func_80075964(min);
    arg2[1] = func_80075964(sec);
    arg2[2] = func_80075964(frm);
}
