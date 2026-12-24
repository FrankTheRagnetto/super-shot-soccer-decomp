/* shootout_event_next - Takes the next waiting match event during a penalty shoot-out kick, giving its plain number, or 0 if nothing has happened. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 a, b, c; } T;
extern u16 D_800F1070;
extern u16 D_800F77A8;
extern T D_800F7CB8[];
extern u16 D_800FB586;
extern u16 D_800FB588;
#define NOW (*(volatile u16 *)&D_800F1070)
s32 shootout_event_next(void) {
    s32 j, r;
    if (D_800F1070 < D_800F77A8) {
        j = NOW;
        r = D_800F7CB8[j].a;
        D_800FB586 = D_800F7CB8[j].b;
        D_800FB588 = D_800F7CB8[NOW].c;
        D_800F1070++;
        return r;
    }
    return 0;
}
