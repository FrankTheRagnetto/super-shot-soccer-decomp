/* match_period_reset - Resets the match for the start of a half, extra-time half or shoot-out round: nobody controlled or on the ball, clock back to zero with the length from the options, added time drawn, ball on the centre spot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u8 pad[0x18]; s32 x; s32 y; u8 pad2[0x100 - 0x20]; } Obj;
extern u8 D_800E974C, D_800E974D, D_800ECDF8, D_800FB574, D_800F7CD6, D_800FB585, D_800E9665;
extern u8 D_800F0F42, D_800F0EE5, D_800F0F41, D_800F0FAD, D_8010C540, D_800FBE5C, D_800FC1DE;
extern u16 D_800F7C38, D_800F0FAE, D_800E977C, D_800FB58C;
extern u16 D_800D1088[];
extern u8 D_800FA490[];
extern u8 D_800F9530[];
extern Obj D_800F7D28[];
void func_8002EBB4(u8);
void func_8002EC18(u8);
void func_8008BCCC(void);
void func_8008ED80(void);
void func_8002E6C8(s32);
void func_8002017C(void);
void func_80045058(void);

void func_80023864(s8 arg0)
{
    u16 i;

    D_800E974C = D_800E974D = 0x1F;
    D_800F7C38 = 0;
    D_800F0FAE = 0;
    D_800ECDF8 = 0;
    D_800FB574 = 0;
    D_800F7CD6 = 0;
    D_800FB585 = 0;
    D_800E9665 = 1;
    D_800F0EE5 = D_800F0F42 = 0x17;
    D_800E977C = D_800D1088[D_8010C540];
    func_8002EBB4(D_800F0F41);
    func_8002EC18(D_800F0FAD);
    if (arg0 == 1) {
        func_8008BCCC();
    }
    D_800FB58C = 0;
    D_800FBE5C = 0;
    D_800FC1DE = 0;
    for (i = 0; i < 0x16; i++) {
        D_800FA490[i] = 3;
    }
    D_800F9530[23] = 0;
    D_800F7D28[23].x = 0;
    D_800F7D28[23].y = 0;
    func_8008ED80();
    func_8002E6C8(1);
    func_8002017C();
    func_80045058();
}
