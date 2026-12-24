/* player_free_play_move - Behaviour 2 and 3 of a computer-controlled player: keeps moving him toward his current target spot, choosing to stand, turn on the spot, walk, jog, run or sprint (always sprinting in behaviour 3) with the right animations and turns, so the team keeps its shape and makes its runs. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;     /* 0x04 */
    s16 spin;        /* 0x06 */
    s16 unk08;
    s16 unk0A;       /* 0x0A */
    s16 unk0C;
    u8  pad0E[0x2C - 0x0E];
    s32 unk2C;       /* 0x2C */
    s32 speed;       /* 0x30 */
    s32 accel;       /* 0x34 */
    s32 unk38;
    s32 unk3C;       /* 0x3C */
    s32 unk40[4];    /* 0x40 */
    s32 unk50;       /* 0x50 */
    s32 unk54;       /* 0x54 */
    u8  pad58[0x6E - 0x58];
    u16 unk6E;       /* 0x6E */
    u8  unk70;       /* 0x70 */
    u8  pad71[0x8C - 0x71];
    s32 unk8C;       /* 0x8C */
    u8  pad90[0x100 - 0x90];
} Obj;

extern s16 D_800F9560[];
extern u16 D_800FB536;

u8 func_80074FF8();
int func_8002EA64();
int func_800380E8();
int func_8004B55C();
int func_8004B598();
void func_800149AC();
u16 func_80036AC0();
int func_8001C3B0();
void func_8001C3F0();
u16 func_8004CB38();
int func_8004CB70();
int func_80075D48();
u8 func_8004E038(Obj *, s8);
int func_8004D8C8();
int func_800369D4();
int func_80037CE0();
int func_80037BE0();
int func_80037E28();
int func_800378F0();
int func_80037A40();
int func_80037850();

void func_80036DFC(Obj *obj, u8 id) {
    s32 pos;
    s32 a;
    s32 h;
    u16 r;
    s32 k;
    s32 w;
    s32 f;
    s16 d;
    s32 m;

    f = 0;
    while (func_8002EA64(obj) == 0) {
        if (f == 1 && D_800FB536 != 4) {
            obj->unk8C = pos;
            a = func_8004B55C(obj);
        } else {
            a = func_800380E8(obj, id, 0);
            f = 0;
        }
        h = func_8004B598(obj);
        func_800149AC(1);
        r = func_80036AC0(obj, id, a, h);
        if (obj->unk02 == 3 && ((r & 0xF8) == 0x20 || (r & 0xF8) == 0x30)) {
            r = (r & 0xF) | 0x40;
        }
        switch (r) {
        case 0:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            func_8001C3B0(obj, id, 0x14, 0x100, 0xE3, 0);
            if (func_8004D8C8(obj, id, &pos) != 1) {
                f = 0;
            } else {
                f ^= 1;
            }
            func_800369D4(obj, id, (func_80074FF8() & 3) | 4);
            break;
        case 1:
            obj->spin = D_800F9560[id];
            obj->speed = obj->accel = 0;
            func_8001C3B0(obj, id, 0, 0x100, 0xE3, 0);
            if (func_8004D8C8(obj, id, &pos) != 1) {
                f = 0;
            } else {
                f ^= 1;
            }
            func_800369D4(obj, id, (func_80074FF8() & 7) + 4);
            break;
        case 2:
            h = D_800F9560[id];
            d = func_8004CB38(obj->unk0A, h);
            if (func_8004CB70(obj->unk0A, D_800F9560[id]) < 0) {
                w = 0;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A + 0x200);
                }
            } else {
                w = 1;
                if (d >= 0x38F) {
                    h = (s16)(obj->unk0A - 0x200);
                }
            }
            obj->spin = h;
            d = func_8004CB38(obj->unk0A, D_800F9560[id]);
            obj->speed = obj->accel = 0;
            d = d / 14;
            func_8001C3F0(obj, id, 0x1DE, 0x100, d, w);
            do {
                if (obj->unk70 & 0x80) {
                    break;
                }
                func_800149AC(1);
            } while (obj->unk02 == obj->action);
            break;
        case 0x10:
            obj->spin = h;
            obj->heading = h;
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = func_80075D48(obj->unk40[0], 0x4CC);
            func_8001C3B0(obj, id, 0x22, 0x200, 0xE3, func_8004E038(obj, 0));
            func_80037CE0(obj, id, 8, r);
            break;
        case 0x11:
            if (func_8004CB70(h, D_800F9560[id]) < 0) {
                k = 0x1CC;
            } else {
                k = 0x1CD;
            }
            obj->spin = h;
            obj->heading = h;
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = func_80075D48(obj->unk40[0], 0x4CC);
            func_8001C3B0(obj, id, k, 0x200, 0xE3, func_8004E038(obj, k));
            func_80037CE0(obj, id, 8, r);
            break;
        case 0x20:
            obj->spin = h;
            obj->unk2C = func_80075D48(obj->unk40[0], 0x800);
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                func_8001C3F0(obj, id, 0x1FA, 0x159, 0xE3, 0);
                if (func_80037BE0(obj, id, 4, r, h, 0x30) == -1) {
                    break;
                }
            }
            func_8001C3B0(obj, id, 0x30, 0x159, 0xE3, func_8004E038(obj, 0));
            func_80037E28(obj, id, 8, r, h, 0xE3);
            break;
        case 0x21:
            if (func_8004CB70(h, D_800F9560[id]) < 0) {
                k = 0x32;
            } else {
                k = 0x33;
            }
            obj->spin = h;
            obj->unk2C = func_80075D48(obj->unk40[0], 0x800);
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                func_8001C3F0(obj, id, 0x1FA, 0x159, 0xE3, 0);
                if (func_80037BE0(obj, id, 4, r, h, k) == -1) {
                    break;
                }
            }
            func_8001C3B0(obj, id, k, 0x159, 0xE3, func_8004E038(obj, k));
            func_80037E28(obj, id, 8, r, h, 0xE3);
            break;
        case 0x28:
            obj->heading = h;
            obj->spin = D_800F9560[id];
            obj->speed = 0;
            obj->accel = 0x5000;
            obj->unk2C = func_80075D48(obj->unk40[0], 0x800);
            func_8001C3B0(obj, id, 0x52, 0x133, 0xE3, 0);
            func_80037CE0(obj, id, 8, r);
            break;
        case 0x30:
            obj->unk2C = obj->unk40[0];
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                obj->spin = h;
                func_8001C3F0(obj, id, 0x1FC, 0x180, 0xE3, 0);
                if (func_80037BE0(obj, id, 4, r, h, 0x34) == -1) {
                    break;
                }
            } else if (func_8004CB38(obj->unk0A, h) > 0x600) {
                func_800378F0(obj, id, h);
            }
            w = func_8004E038(obj, 0);
            obj->spin = h;
            func_8001C3B0(obj, id, 0x34, 0x180, 0xE3, w);
            func_80037E28(obj, id, 8, r, h, 0x155);
            break;
        case 0x31:
            if (func_8004CB70(h, D_800F9560[id]) < 0) {
                k = 0x36;
            } else {
                k = 0x37;
            }
            obj->unk2C = obj->unk40[0];
            obj->accel = obj->unk3C;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                obj->heading = h;
                obj->spin = h;
                func_8001C3F0(obj, id, 0x1FC, 0x180, 0xE3, 0);
                if (func_80037BE0(obj, id, 4, r, h, k) == -1) {
                    break;
                }
            } else if (func_8004CB38(obj->unk0A, h) > 0x600) {
                func_800378F0(obj, id, h);
            }
            obj->spin = h;
            func_8001C3B0(obj, id, k, 0x180, 0xE3, func_8004E038(obj, k));
            func_80037E28(obj, id, 8, r, h, 0x155);
            break;
        case 0x40:
            obj->unk2C = obj->unk54;
            obj->accel = obj->unk50;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                func_80037850(obj, id, h);
                if (func_80037BE0(obj, id, 4, r, h, 0x38) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    w = 0x12;
                } else {
                    w = 0x2A;
                }
            } else {
                if (func_8004CB38(obj->unk0A, h) > 0x600) {
                    func_80037A40(obj, id, h);
                }
                w = func_8004E038(obj, 0);
            }
            obj->spin = h;
            func_8001C3B0(obj, id, 0x38, 0x1C5, 0xE3, w);
            func_80037E28(obj, id, 8, r, h, 0x1C7);
            break;
        case 0x41:
            if (func_8004CB70(h, D_800F9560[id]) < 0) {
                k = 0x3A;
            } else {
                k = 0x3B;
            }
            obj->unk2C = obj->unk54;
            obj->accel = obj->unk50;
            m = obj->unk6E & 0xFFFE;
            if (m == 0x14 || m == 0) {
                func_80037850(obj, id, h);
                if (func_80037BE0(obj, id, 4, r, h, k) == -1) {
                    break;
                }
                if (!(k & 1)) {
                    w = 0x12;
                } else {
                    w = 0x2A;
                }
            } else {
                if (func_8004CB38(obj->unk0A, h) > 0x600) {
                    func_80037A40(obj, id, h);
                }
                w = func_8004E038(obj, 0);
            }
            obj->spin = h;
            func_8001C3B0(obj, id, k, 0x1C5, 0xE3, w);
            func_80037E28(obj, id, 8, r, h, 0x1C7);
            break;
        }
    }
}
