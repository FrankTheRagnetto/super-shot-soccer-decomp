/* keeper_ball_meet_point_set - Chooses the spot where the goalkeeper goes to meet the ball (the first point he can reach in time, the nearest point of the ball's path, where it crosses his goal line or where it passes level with him) and says whether he can get there. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent;
extern Ent D_800F7918[];
int func_80075D48();
int func_800858E4();
u32 func_800835EC();
u32 func_800832C8();
int func_800837FC();
int func_80086004();
int func_800868E4();
int func_800869E4();
u32 func_8004B55C();

s32 func_80083830(u8 *arg0, u8 arg1, u8 arg2) {
    s32 r;
    s32 h;
    u32 idx;
    s32 ok;
    s32 buf[2];

    r = -1;
    h = func_80075D48(0xF5C28, *(s32 *)(arg0 + 0x64));
    if (arg2 != 2 && func_800858E4(arg0, arg1) == 0) {
        arg2 = 2;
    }
    switch (arg2) {
    case 2:
        idx = func_800835EC(arg0, arg1, h);
        if (idx < 6) {
            idx = func_800832C8(arg0, arg1, h);
        }
        arg0[0xC0] = idx;
        func_800837FC(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        ok = D_800F7918[idx].c < h;
        goto check;
    case 4:
        if (func_80086004(arg1, buf) != 0) {
            goto c4ok;
        }
    case 3:
        idx = func_800832C8(arg0, arg1, h);
        arg0[0xC0] = idx;
        func_800837FC(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        r = 0;
        break;
    c4ok:
        if (func_800868E4(arg0, arg1, 0x1B33334, 0x2AAAA9) != 0) {
            goto set8c;
        }
        goto chk;
    case 5:
        if (func_80086004(arg1, buf) != 0) {
            if (func_800869E4(arg0, arg1, *(s32 *)(arg0 + 0x1C), 0x111110, 0x199999) == 0) {
                goto chk;
            }
        }
    set8c:
        idx = func_800832C8(arg0, arg1, h);
        arg0[0xC0] = idx;
        *(s32 *)(arg0 + 0x8C) = D_800F7918[idx].a;
        *(s32 *)(arg0 + 0x90) = D_800F7918[idx].b;
        r = 0;
        break;
    chk:
        ok = func_8004B55C(arg0) < 0x4840;
    check:
        if (ok) {
            r = 0;
        }
        break;
    case 6:
        idx = func_800832C8(arg0, arg1, h);
        arg0[0xC0] = idx;
        func_800837FC(arg0, D_800F7918[idx].a, D_800F7918[idx].b);
        r = 0;
        break;
    }
    return r;
}
