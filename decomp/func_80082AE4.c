/* keeper_decide_reaction - Decides what the goalkeeper should do about the ball right now: nothing, go and play it away, make a save in one of four ways, chase the player with the ball or rush out at him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800F9458;
extern u8 D_800F0F42;
extern u32 D_800E9780[];
s32 func_80045FC8(void);
u8 func_80046804(u8);
s32 func_8004685C(u8, s32);
s32 func_80082390(u8);
s32 func_80082994(u8);
u32 func_80082A5C();
s32 func_80085E54(u8);
s32 func_80086004(u8, u8 *);
s32 func_800868AC(u8);
s32 func_800868E4(u8 *, u8, s32, s32);
s32 func_800869E4(u8 *, s32, s32, s32, s32);
int func_800858E4();
int func_80085AC0();

u8 func_80082AE4(u8 *p, u8 id, u8 *out, s32 mode)
{
    u8 r = 0;
    s32 k;
    s32 t;
    s32 v;

    k = (p[0xD3] << 12) + 0x199999;
    *out = 0x3C;
    if (D_800F0F42 == 0x17) {
        if (func_800858E4(p, id) == 0) {
            if (func_80082390(id) == 0) {
                if (func_800868AC(id) != 0) {
                    r = 2;
                } else {
                    r = D_800E9780[id] <= 0x48C83;
                }
            }
        } else {
            if (D_800E9780[id] <= 0x1C70E38) {
                if (func_800868AC(id) != 0) {
                    if (func_800868E4(p, id, 0x1C00000, 0x2AAAA9) == 0) {
                        if (func_80082A5C(p, id) < 0x2D) {
                            if (func_80086004(id, out) == 0) r = 3;
                            if (func_80085E54(id) == -1) r = 4;
                        }
                    } else if (func_800869E4(p, id, *(s32 *)(p + 0x1C), 0x111110, k) == 0) {
                        if (func_80082A5C(p, id) < 0x1E) {
                            if (func_80085E54(id) == -1) r = 5;
                        }
                    } else {
                        if (D_800E9780[id] <= 0x28D70) {
                            if (D_800F9458 <= 0x3BFFF) r = 3;
                        }
                    }
                } else {
                    if (func_800868E4(p, id, 0x1C00000, 0x2AAAA9) == 0) {
                        if (func_80082A5C(p, id) < 0x1E) {
                            if (D_800E9780[id] <= 0x1C6E38) r = 1;
                        }
                    }
                }
            }
        }
    } else {
        t = func_800868AC(id);
        if (t == 1) {
            v = 0x199999;
            if (mode == t) v = 0x222221;
            if (func_8004685C(id, v) == 0) {
                if (func_80046804(id) == 0x1E) {
                    r = 6;
                } else if (func_80045FC8() == t) {
                    if (func_80085AC0(id) == 0) {
                        r = 6;
                    } else if (func_80082994(id) == 0) {
                        r = 7;
                    }
                }
            }
        }
    }
    return r;
}
