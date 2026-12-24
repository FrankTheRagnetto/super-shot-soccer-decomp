/* cup_group_screen - Runs the Cup group-table screen: the player's row blinks, left and right flip through the eight groups, and the menu offers play the match, save or quit; without the menu it just waits for Cross. */
typedef int s32; typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
extern u16 D_800F0E8E;
extern u8 D_800F9550;
extern u16 D_800F0FB0;
extern u8 D_800F0FA6;
extern char D_8009F6B4[];
extern char D_8009F6BC[];
extern char D_8009F6C4[];
void func_80015B0C(u16);
void func_80015B98(u16);
void func_80015ED8(s32, s32);
int func_8008A2F4(u8, u16 *, u16, int);
s32 func_8008A430(u8, u16 *, u16, s32);
void func_8008CFA8(u8, s8);
void func_8008DFF0(s32);
void func_80093F7C(s32, unsigned int);
void func_800941E0(s32);
void func_800942A8(s32);
void func_80096438(s32, s32, void *);
void func_800964B0(s32);
void func_800964EC(s32);
void func_800149AC();
void func_80015D08();
void func_80017B5C();

typedef struct {
    s32 a;
    s32 b;
    u16 sel;
    u16 page;
} Params;

void func_80015F2C(s32 arg0) {
    Params st;
    u16 cnt;
    u16 k;
    u32 page;
    u32 id;

    while (1) {
        st.a = 0xFFF56000;
        page = D_800F0E8E;
        id = page;
        page >>= 2;
        st.page = page;
        k = id & 3;
        st.b = k * 0x18000 - 0x20000;
        if (arg0 == 1) {
            if (D_800F9550 == 0) {
                func_80093F7C((s32)D_8009F6B4, 1);
                goto start;
            retry:
                func_800942A8(1);
                func_800941E0(8);
                func_800149AC(10);
                func_80017B5C(3);
                func_800149AC(1);
                func_8008CFA8(1, 1);
                func_800149AC(3);
                continue;
            }
            func_80093F7C((s32)D_8009F6BC, 1);
        start:
            st.sel = 0;
            func_800149AC(1);
            cnt = 0;
            func_80015B98(st.page);
            func_80096438(0x42, 0, &st);
            while (1) {
                if (func_8008A2F4(0, &st.sel, 3, 1) == 1) {
                    func_80015B0C(st.sel);
                }
                if (cnt >= 0x58) {
                    if (func_8008A430(0, &st.page, 8, 1) == 1) {
                        func_80015B98(st.page);
                        if (st.page == D_800F0E8E >> 2) {
                            func_800964EC(0x42);
                        } else {
                            func_800964B0(0x42);
                        }
                    }
                } else {
                    func_80015ED8(k + 0x25, cnt);
                }
                func_80015D08(st.page);
                if (cnt < 9) goto loop;
                if (!(D_800F0FB0 & 0x40)) goto loop;
                func_8008DFF0(3);
                if (st.sel == 0) {
                    return;
                }
                if (st.sel == 1) {
                    goto retry;
                }
                D_800F0FA6 = 2;
                return;
            loop:
                if (cnt < 300) {
                    cnt++;
                }
                func_800149AC(1);
            }
        } else {
            func_80093F7C((s32)D_8009F6C4, 1);
            func_800149AC(1);
            cnt = 0;
            func_80015B98(st.page);
            func_80096438(0x42, 0, &st);
            while (func_80015ED8(k + 0x25, cnt), func_80015D08(st.page), cnt < 9 || !(D_800F0FB0 & 0x40)) {
                if (cnt < 300) {
                    cnt++;
                }
                func_800149AC(1);
            }
            func_8008DFF0(3);
            return;
        }
    }
}
