/* match_load_task - Background job that loads everything a match needs from the disc (pitch, stadium, kits, goalkeepers, referee, heads, effects, animations, sounds) while the pre-match screens are showing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad00[0x6A];
    u8 unk6A;
    u8 pad6B[0x100 - 0x6B];
} Obj;
extern Obj D_800F7D28[];
extern u8 D_800E965C;
extern u8 D_800EC570;
extern s8 D_800F7C18;
extern u8 D_800F9552;
extern u32 D_800F9AA0;
extern u8 D_800F9AA8[];
extern u16 D_800E971C;
extern u16 D_800E971E;
extern u8 D_800F7C54;
extern u8 D_800F7C55;
extern u8 D_800F7C5B;
extern u8 D_800F7C5D;
typedef struct { u8 pad[0xD8]; u8 unkD8[0x180 - 0xD8]; } S97E0;
extern S97E0 D_800E97E0[];
extern s8 D_800F7851;
extern s8 D_801034E9;
extern s32 D_800E9654;
void func_80014F88(s32);
void func_80014FBC(s32);
void func_8001501C(s32, s32);
void func_800150B4(s32, s32);
void func_80015118(void);
void func_80015144(u16, u16, u16);
void func_80015354(u16, s32);
void func_80015388(u16, s32, s32, s32);
void func_80015460(void);
void func_8001557C(void);
void func_800155DC(void);
void func_8001A714(void);
void func_800200FC(void);
void func_80026CAC(void);
void func_8002BD8C(void);
void func_800596C8();
void func_80074B04(s32);
void func_8008D8C0(void);
void func_80096710(s32);
void func_80096760(s32);
void func_800206F4();
void func_800149AC();
int func_80014AE0();

void func_80014CB4(void) {
    s32 i;
    Obj *p;
    s32 t;
    s32 j;
    S97E0 *q;
    u8 *d;

    D_800EC570 = 0;
    if (D_800F7C18 == 0) {
        func_80096710(8);
    }
    func_80074B04(0x119);
    func_80074B04(0x1B5);
    func_80074B04(0x1B6);
    func_80074B04(0x1B7);
    D_800EC570++;
    func_8001557C();
    D_800EC570++;
    func_80014F88(D_800E965C);
    D_800EC570++;
    func_80014FBC(D_800F9552);
    D_800EC570++;
    func_80015354(0xA, 2);
    func_8001A714();
    D_800EC570 = 7;
    func_8008D8C0();
    func_80015354(9, 4);
    func_800150B4(D_800F7C54, 1);
    func_800150B4(D_800F7C55, 2);
    func_80015144(D_800E971C, D_800F7C5B, 1);
    func_80015144(D_800E971E, D_800F7C5D, 2);
    func_80015118();
    q = D_800E97E0;
    for (i = 18; i < 29; i++) {
        func_800206F4(q[i].unkD8, 0x19, 7);
    }
    if (D_800F7851 == 0) {
        func_80015388(0xF1, 0x83, 0x17, 0xF);
    } else {
        func_80015388(0xF2, 0x83, 0x17, 0xF);
    }
    func_800155DC();
    func_80074B04(8);
    func_800596C8(D_800E971C, 0);
    func_800596C8(D_800E971E, 1);
    func_80015460();
    func_8001501C(8, 0x28);
    while (D_801034E9 == 1) {
        func_800149AC(1);
    }
    t = D_800E9654;
    D_800F9AA0 = t;
    j = 0x12;
    i = 0;
    d = D_800F9AA8;
    p = D_800F7D28;
    for (; i < 22; j++, i++, p++) {
        {
u16 k;
k = j;
if (i) q = 0;
D_800E9654 = t;
t += 0x1194;
*(u8 *)(i + (u32)d) = p->unk6A;
func_8001501C(p->unk6A, k);
}
        if (i == 15) {
            func_80096760(15);
        }
    }
    D_800E9654 = t;
    func_8002BD8C();
    func_80026CAC();
    func_800200FC();
    D_800EC570 = 9;
    func_80014AE0();
}
