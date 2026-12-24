/* special_fx_23_setup - Gets ready the on-screen pieces of the effect for special-shot kind 23 (a rising 3D shape plus a turning 3D piece) for one team. */
#include "m2c_macros.h"
typedef struct {
    void *p0, *p1, *p2, *p3;
    void *p4, *p5, *p6, *p7, *p8;
    int pad[9];
    unsigned short h48;
} S;
void shotfx_rising_model_init(S *, unsigned short, unsigned char, unsigned char);
void fx_piece_reset_0x34(void *, unsigned short, unsigned char, unsigned char);
void special_fx_23_setup(S *arg0, unsigned char *arg1, unsigned short arg2, unsigned char arg3) {
    arg0->h48 = arg2;
    arg0->p0 = (void *)0x1F800000;
    arg0->p1 = (void *)0x1F800020;
    arg0->p2 = (void *)0x1F800040;
    arg0->p4 = (void *)0x1F800060;
    arg0->p5 = (void *)0x1F800080;
    arg0->p6 = (void *)0x1F8000A0;
    arg0->p7 = (void *)0x1F8000C0;
    arg0->p8 = (void *)0x1F8000D0;
    shotfx_rising_model_init(arg0, arg0->h48, arg1[2], arg3);
    fx_piece_reset_0x34(&arg0->p4, arg0->h48, arg1[3], arg3);
}
