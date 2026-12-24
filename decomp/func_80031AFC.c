/* dribble_jog_touch - While the player in control runs with the ball at normal speed, he taps it ahead with small touches, and uses his body to slow or push aside an opponent who gets too close. (name and description are a best reading, not yet confirmed) */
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
    s32 pos[3];
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x48 - 0x38];
    s32 unk48;
    s32 unk4C;
    u8  pad50[0x6E - 0x50];
    u16 unk6E;
    u8  pad70[0x73 - 0x70];
    u8  unk73;
    u16 unk74;
    u8  pad76[0x80 - 0x76];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;

extern Obj D_800F7D28[24];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u16 D_800D1494[];

void func_8001C3B0(void *, u8, u16, u16, s16, u8);
void func_80030324(void *, u8, s16, u16, s32, s32);
s32 func_80030B24();
s32 func_8004B634();
void func_8004B680();
s32 func_8004B708();
s32 func_8004CB38();
s32 func_8004CB70();
int func_8004E104();
int func_800308F8();
void func_8001C3F0();
void func_800306B0();
int func_80030D10();

void func_80031AFC(Obj *p, u8 id, u16 pw) {
    s16 h;
    s16 a;
    s32 t;
    u16 n;
    u16 anim;
    s16 d;
    s32 r;

    h = p->unk80;
    a = p->unk0A;
    t = func_80030B24(p, id);
    if (t == 0x1F) {
        if (func_800308F8(p, id, 0x24, 0x180, 0xB64) == -1) {
            return;
        }
        p->accel = p->unk48;
        p->unk2C = p->unk4C;
        p->heading = p->spin = h;
        if ((p->unk6E & 0xFFFE) == 0x24) {
            p->unk74 = D_800D1494[p->unk73];
        } else {
            func_8001C3F0(p, id, 0x24, 0x180, 0xE3, 0);
        }
        if (pw >= 3) {
            n = 14;
        } else {
            n = 7;
        }
        func_80030324(p, id, h, n, 0x1CCC, 0x28F5C);
        if (n > 0x10) {
            n = 0x10;
        }
        func_800306B0(p, id, 1, h, a, n, 1);
        return;
    }
    anim = 0x24;
    d = func_8004CB38(p->unk0A, D_800F9560[t]);
    if (d < 0x300) {
        if (func_80030D10(t, 0) == 1) {
            if ((u32)func_8004CB38(p->unk0A, D_800F7D28[t].heading) < 0x400) {
                if (D_800E9780[t] < 0xFFFC03FC) {
                    if (p->speed < D_800F7D28[t].speed) {
                        D_800F7D28[t].speed = p->speed;
                    }
                }
            }
        }
    } else if (d < 0x500) {
        if (func_80030D10(t, 0) == 1) {
            if (func_8004CB70(p->unk0A, D_800F9560[t]) > 0) {
                if ((u32)func_8004CB38((s16)(p->unk0A - 0x400), D_800F7D28[t].heading) < 0x400) {
                    D_800F7D28[t].speed = 0;
                    r = func_8004B634(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x1B4E8;
                    func_8004B680(p, func_8004B708(p, t), r, D_800F7D28[t].pos);
                }
            } else {
                if ((u32)func_8004CB38((s16)(p->unk0A + 0x400), D_800F7D28[t].heading) < 0x400) {
                    D_800F7D28[t].speed = 0;
                    r = func_8004B634(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x1B4E8;
                    func_8004B680(p, func_8004B708(p, t), r, D_800F7D28[t].pos);
                }
            }
        }
    } else {
        if (func_80030D10(t, 0) == 1) {
            if (func_8004CB70(p->unk0A, D_800F9560[t]) > 0) {
                anim = 0x25;
            }
            if ((u32)func_8004CB38(p->unk0A, D_800F7D28[t].heading) >= 0x38F) {
                D_800F7D28[t].speed = 0;
                r = func_8004B634(p, D_800F7D28[t].pos[0], D_800F7D28[t].pos[1]) + 0x369D0;
                func_8004B680(p, func_8004B708(p, t), r, D_800F7D28[t].pos);
            }
        }
    }
    p->accel = p->unk48;
    p->unk2C = p->unk4C;
    p->heading = p->spin = h;
    func_8001C3B0(p, id, anim, 0x199, 0xE3, func_8004E104(p, 0));
    func_80030324(p, id, h, 8, 0x1CCC, 0x28F5C);
    func_800306B0(p, id, 1, h, a, 8, 1);
}
