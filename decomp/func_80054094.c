/* special_fx_10_setup - Prepares the pieces of the on-screen effect of special-shot kind 10 (shots 0x1E-0x20, owned by teams 4, 20 and 29) for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    char pad14[0x474 - 0x14];
    void *p474;
    void *p478;
    void *p47C;
    void *p480;
    void *p484;
    char pad488[0x8E8 - 0x488];
    void *p8E8;
    void *p8EC;
    char pad8F0[0xE08 - 0x8F0];
    u16 unkE08;
} S80054094;

void shotfx_circling_wall_init(void *a, u16 b, u8 c, u8 d);
void shotfx_ground_ring_init(void *a, u16 b, u8 c, u8 d);

void special_fx_10_setup(S80054094 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 t;
    arg0->unkE08 = arg2;
    arg0->p0 = (void *)0x1F800000;
    arg0->p4 = (void *)0x1F800020;
    arg0->p8 = (void *)0x1F800040;
    t = arg3;
    arg0->pC = (void *)0x1F800050;
    arg0->p10 = (void *)0x1F800060;
    arg0->p474 = (void *)0x1F80006C;
    arg0->p478 = (void *)0x1F80008C;
    arg0->p47C = (void *)0x1F8000AC;
    arg0->p480 = (void *)0x1F8000BC;
    arg0->p484 = (void *)0x1F8000CC;
    arg0->p8E8 = (void *)0x1F8000D8;
    arg0->p8EC = (void *)0x1F8000F8;
    shotfx_circling_wall_init(arg0, arg0->unkE08, arg1[2], t);
    shotfx_circling_wall_init(&arg0->p474, arg0->unkE08, arg1[3], t);
    shotfx_ground_ring_init(&arg0->p8E8, arg0->unkE08, arg1[4], t);
}
