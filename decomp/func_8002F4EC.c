/* player_shoot_task - Plays a shot at goal: the player swings his leg back while the shoot button is held to fill the power gauge, then strikes, with a different move for long, powerful or behind-him shots. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x7E - 0x38];
    s16 unk7E;
    u8  pad80[0xBF - 0x80];
    u8  unkBF;
    u8  shot_power;
    u8  padC1[0x100 - 0xC1];
} Obj;
typedef struct {
    s32 a0;
    s16 a4;
    u8 a6;
    u8 a7;
    u16 a8;
    u16 aA;
} Kick;
extern Obj D_800F7D28[24];
extern Kick D_800D2A88[];
extern u16 D_800F7D0C[];
extern u16 D_800F77BC[];
extern s16 D_800F9560[];
u8 func_8001C7B4(u16);
void func_8002E960(u8);
s32 func_8004B908(void *, u8);
void func_8004C174(s32, u8, s16, u16);
u16 func_8004CB38(s16, s16);
void func_8004DD58(void *);
s16 func_8007A084(s32, u8, s32);
int func_80087958();
int func_8002FC84();
int func_8002FA94();
void func_8001C3F0();
void func_8001C598();
void func_8003426C();
void func_800149AC();

void func_8002F4EC(Obj *o, u8 idx) {
    s32 flag;
    u8 wait;
    s16 ang;
    u32 k;
    u8 b;
    u8 n;
    u16 anim;
    s16 off;
    s32 v;
    s32 v2;
    u16 dir;
    u16 m;
    u16 i;
    s16 s;
    Kick *e;

    wait = o->unkBF;
    if (func_8002FC84(o, idx, 0x19A1) == -1) {
        func_8002E960(idx);
        return;
    }
    ang = func_8007A084((s32)o, idx, 0);
    k = func_8002FA94(o, idx, ang);
    flag = k & 0x80;
    k &= 0xF;
    o->spin = ang;
    D_800F7D28[23].accel = o->accel = -(o->speed / 12);
    D_800F7D28[23].speed = o->speed;
    D_800F7D28[23].heading = o->heading;
    if (k < 4) {
        b = func_80087958(idx) & 0xFE;
        if (flag) {
            b |= 1;
        }
        func_8001C3F0(o, idx, 0xC, 0x100, 0x71, b);
        if (o->flags & 4) {
            if (wait == 0) {
                m = o->flags & 3;
                for (i = 0; i < 16; i++) {
                    if (!(D_800F7D0C[m] & D_800F77BC[m])) {
                        break;
                    }
                    if (func_80087958(idx) >= 16) {
                        break;
                    }
                    func_800149AC(1);
                }
            } else {
                func_800149AC(1);
            }
        } else {
            func_800149AC(o->shot_power);
        }
        if ((u32)func_8004B908(o, idx) > 0x3FF001) {
            k = (u8)(k + 2);
        }
        if ((u16)func_80087958(idx) >= 8) {
            k = (u8)(k + 1);
        }
    }
    e = &D_800D2A88[k];
    b = e->a7;
    n = e->a6;
    anim = e->a8;
    off = e->a4;
    v = e->a0;
    n = n - b;
    if (n == 0) {
        n = 1;
    }
    b = b * 2;
    if (flag) {
        anim ^= 1;
        off = -off;
        v2 = ang + e->aA;
        dir = v2 & 0xFFF;
    } else {
        dir = (ang - e->aA) & 0xFFF;
    }
    if (k < 4) {
        func_8001C3F0(o, idx, anim, 0x100, 0x71, b);
        o->unk7E = (s16)func_8004CB38(dir, o->unk0A) / n;
        func_8003426C(o, idx, n, ang, (s16)(dir + off), v, 0);
        o->spin = dir;
        o->vz = 0;
        o->gravity = 0x1000;
        func_800149AC(n);
        o->accel = -o->speed / (u8)((func_8001C7B4(anim) >> 2) + 1);
        func_8004C174((s32)o, idx, ang, 0);
        func_8004DD58(o);
        s = D_800F9560[idx];
        func_8001C598(o, idx, 0, 0x100, 0xE3, 0);
        o->spin = s;
    } else {
        func_8001C3F0(o, idx, anim, 0x100, 0, b);
        func_8003426C(o, idx, n, ang, (s16)(dir + off), v, 1);
        func_800149AC(5);
        o->unk7E = 0xB6;
        o->spin = dir;
        o->vz = 0;
        o->gravity = 0x1000;
        func_800149AC(10);
        func_8004C174((s32)o, idx, ang, 0);
        o->accel = -(o->speed / 14);
        func_800149AC(14);
        o->accel = 0;
        o->speed = 0;
        func_800149AC(0x16);
        o->speed = 0x59F3;
        func_800149AC(0x11);
        o->speed = 0;
        func_8004DD58(o);
        func_8001C598(o, idx, 0, 0x100, 0xE3, 0);
    }
    func_800149AC(2);
    func_8002E960(idx);
}
