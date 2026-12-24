/* special_fx_29_setup - Gets ready the on-screen pieces of the effect for special-shot kind 29 (a spinning flash on the ball, sprites and two more 3D pieces) for one team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
    void *p18;
    void *p1C;
    void *p20;
    void *p24;
    char pad28[0x4C - 0x28];
    void *p4C;
    char pad50[0x470 - 0x50];
    void *p470;
    char pad474[0x490 - 0x474];
    u16 unk490;
} S800580C4;

void fx_matrix_reset_28(void *a, u16 b, u8 c, u8 d);
void shotfx_ball_flash_init(void *a, u16 b, u8 c, u8 d);
void shotfx_ball_light_rays_init(void *a, u16 b, u8 c, u8 d);
void fx_model_piece_init_b(void *a, u16 b, u8 c, u8 d);

void special_fx_29_setup(S800580C4 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 t;

    arg0->unk490 = arg2;
    arg0->p0 = (void *)0x1F800000;
    arg0->p4 = (void *)0x1F800020;
    arg0->p8 = (void *)0x1F800040;
    t = arg3;
    arg0->pC = (void *)0x1F800060;
    arg0->p10 = (void *)0x1F800080;
    arg0->p14 = (void *)0x1F8000A0;
    arg0->p18 = (void *)0x1F8000C0;
    arg0->p1C = (void *)0x1F8000E0;
    arg0->p20 = (void *)0x1F8000F0;
    arg0->p24 = (void *)0x1F8000F8;
    arg0->p4C = (void *)0x1F800104;
    arg0->p470 = (void *)0x1F800128;
    fx_matrix_reset_28(arg0, arg0->unk490, arg1[2], t);
    shotfx_ball_flash_init(&arg0->p4C, arg0->unk490, arg1[3], t);
    shotfx_ball_light_rays_init((char *)arg0 + 0x7C, arg0->unk490, arg1[4], t);
    fx_model_piece_init_b(&arg0->p470, arg0->unk490, arg1[5], t);
}
