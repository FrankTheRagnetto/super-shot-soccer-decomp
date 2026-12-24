/* result_screen_run - Shows the score screen at half time and at the end of a match (goals per period and the match statistics), lets the player pick between the goal list and continuing, and returns when he continues. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_80098FAC[];
extern u16 D_800F0FB0[2];

void func_80096710();
void func_80093F7C();
void func_800897D8();
void func_800898F4();
void func_800149AC();
u16 func_80096544();
void func_8008B5D0();
void func_8008BD3C();
void func_8008AC98();
void func_8008A9BC();
void func_8008BD8C();
void func_8008DFF0();
void func_80096598();
void func_80089B08();
void func_800941A0();

void func_800895E0(void)
{
    s32 cur;
    s32 prev;
    u16 a;
    u16 b;

    func_80096710(0xF);
    func_80093F7C(D_80098FAC, 0);
    prev = 0;
    func_800897D8();
    cur = 0;
    func_800898F4();
    func_800149AC(1);
    a = func_80096544(9);
    b = func_80096544(8) - 1;
    func_8008B5D0(9);
    func_8008BD3C(1);
    func_8008AC98();
    while (1) {
        func_800897D8();
        func_800898F4();
        func_8008A9BC();
        func_8008BD8C();
        if (D_800F0FB0[0] & 0x8000) {
            cur = 0;
        } else if (D_800F0FB0[0] & 0x2000) {
            cur = 1;
        } else if (D_800F0FB0[0] & 0x10) {
            cur = 1;
            if (cur == prev) {
                func_8008DFF0(5);
            }
        }
        if (cur != prev) {
            func_8008DFF0(5);
            prev = cur;
            if (cur == 0) {
                func_80096598(9, a);
                func_80096598(8, (u16)(b + 1));
            } else {
                func_80096598(9, (u16)(a + 1));
                func_80096598(8, b);
            }
        }
        if (D_800F0FB0[0] & 0x40) {
            func_8008DFF0(3);
            func_800149AC(1);
            if (cur == 1) {
                break;
            }
            func_80089B08();
            func_80093F7C(D_80098FAC, 0);
            func_800897D8();
            func_800898F4();
        }
        func_800149AC(1);
    }
    func_8008BD3C(0);
    func_8008B5D0(5);
    func_800941A0();
}
