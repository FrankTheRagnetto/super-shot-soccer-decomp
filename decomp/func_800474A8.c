/* special04_pop_up_and_strike - Special kind 4: the player flicks the ball straight up in the air and, if it comes down at the right height and close to him, strikes it at goal before it lands. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u32 D_800E9780[];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern u8 D_800F7D28[];
extern s32 D_800F9448;
int func_8002FC84();
int func_8002E960();
void func_800459B8();
int func_8004B834();
int func_8004CB38();
void func_8001C3F0();
void func_8003426C();
void func_8004DDB0();
void func_8008EE90();
void func_80079F84();
void func_8004EF9C();
void func_8004C940();
void func_8004DD58();

void func_800474A8(u8 *arg0, u8 i) {
    s32 t;
    s32 r;

    s32 v;
    s32 pad[2];


    t = arg0[0xD1];
    if (func_8002FC84(arg0, i, 0x2341) == -1) {
        arg0[0xD1] = 0x6A;
        func_8002E960(i);
        return;
    }
    func_800459B8(i, t);
    r = func_8004B834(arg0, i);
    *(s16 *)(arg0 + 6) = r;
    v = (s16)func_8004CB38(r, *(s16 *)(arg0 + 0xA));
    func_8001C3F0(arg0, i, 0xA8, 0x80, v / 16, 0);
    func_8003426C(arg0, i, 0x10, r, (s16)(r + 0x105), 0x508DF, 1);
    func_8004DDB0(arg0, 8);
    *(s16 *)(arg0 + 4) = r;
    if (i == D_800F0EE5) {
        func_8008EE90();
        *(s32 *)(arg0 + 0x30) = 0;
        *(s32 *)(arg0 + 0x34) = 0;
        func_80079F84(r, 0, 0, 0x28000, 0x1000, 1);
        D_800F7D28[0x17D1] = 4;
        D_800F7D28[0x17D0] = i;
        D_800F0F42 = 0x17;
        D_800F7C71 = i;
        func_8004EF9C(arg0, i, 6, 3);
    }
    func_8004DDB0(arg0, 0x28);
    *(s16 *)(arg0 + 0x74) = 0x100;
    func_8004DDB0(arg0, 0x2C);
    if (i == D_800F0EE5) {
        if (D_800E9780[i] < 0x4840) {
            if (D_800F9448 > 0x155554) {
                if (D_800F9448 <= 0x1DDDDC) {
                    func_8004C940(arg0, i, 0x82);
                }
            }
        }
    }
    func_8004DD58(arg0);
    arg0[0xD1] = 0x6A;
    func_8002E960(i);
}
