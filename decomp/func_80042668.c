/* ai_clearance_choose - Decides whether a computer player under pressure from a nearby opponent kicks the ball away from his own goal, turning the kick toward the side when the opponent stands in the way. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj { u8 pad00[0x1C]; s32 y; u8 pad20[0x60]; s16 unk80; } Obj;
typedef struct ArgA { u16 angle; u8 pad2[3]; u8 limit; } ArgA;
typedef struct ArgB { s16 heading; u8 pad2; u8 kind; } ArgB;
extern s16 D_800F9560[24];
extern u32 D_800E9780[24];
extern u8 D_800E9658;
u8 func_8004E86C(Obj *, u8);
u8 func_80026070(s32);
u16 func_8004CB38(s16, s16);
u8 func_80074FF8(void);
s16 func_8004B888(Obj *, u8);
u8 func_8004407C(u8, u16);
int func_8004CA70(s16, s16);
s32 func_80042668(Obj *obj, u8 idx, ArgA *a, ArgB *b) {
    u8 limit;
    s32 n;
    s32 ang;
    u32 dmax;
    u8 rnd;
    s16 dir;
    s16 d;
    limit = a->limit;
    n = func_8004E86C(obj, idx);
    if (func_80026070(idx)) {
        ang = a->angle & 0xFFF;
    } else {
        ang = -a->angle & 0xFFF;
    }
    d = func_8004CB38(ang, D_800F9560[n]);
    dmax = 0xA3C29;
    if (d > 0x600) {
        dmax = 0x1C6E39;
    }
    if (D_800E9780[n] < dmax) {
        rnd = func_80074FF8();
        dir = func_8004B888(obj, idx);
        d = func_8004CB38(dir, D_800F9560[n]);
        dir += 0x800;
        if (d < 0x600) {
            if (rnd < func_8004407C(limit, 200)) {
                s32 h = (s16)func_8004CA70(dir, (obj->y > 0) << 11);
                obj->unk80 = h;
                b->heading = h;
                b->kind = (D_800E9658 & 7) + 2;
                return 0;
            }
        } else {
            if (rnd < limit) {
                b->heading = obj->unk80 = dir;
                b->kind = (D_800E9658 & 7) + 2;
                return 0;
            }
        }
    }
    return -1;
}
