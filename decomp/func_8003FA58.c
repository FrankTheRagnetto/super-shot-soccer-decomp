/* player_block_kick - The defender throws himself in the way of an opponent who is about to kick; if the ball then hits him it bounces off in a random direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 h0; s16 h2; u8 pad[0x34]; } Fr;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x20 - 0x08];
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x70 - 0x38];
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    u8  pad74[0x88 - 0x74];
    Fr *unk88;
    u8  pad8C[0xBE - 0x8C];
    u8  unkBE;
    u8  unkBF;
    u8  shot_power;
    u8  padC1;
    u8  unkC2;
    u8  padC3[0x100 - 0xC3];
} Obj;

u8 func_8001C828(void *);
void func_8002E960(u8);
u8 func_80074FF8(void);
void func_8001C3F0();
void func_8001C598();
void func_80045C30();
void func_8004FDCC();
void func_800149AC();
int SquareRoot0_v3();

extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Obj D_800F7D28[24];
extern u16 D_800F9560[];

void func_8003FA58(Obj *p, u8 n) {
    u8 id;
    s32 s;
    s32 lim;
    s32 lo;
    s32 v;
    s32 done;
    u16 t;
    u16 w;
    u8 flag;
    u32 r;
    Obj *b;
    Fr *f;
    s32 h;

    id = p->shot_power;
    switch (D_800F7D28[id].unkC2) {
    case 2:
        t = 0x11C;
        break;
    case 1:
        t = 0x120;
        if (D_800F7D28[id].shot_power < 8) {
            t = 0x11C;
        }
        break;
    case 3:
        t = 0x120;
        break;
    default:
        t = 0x11C;
        break;
    }
    func_8001C3F0(p, n, t, 0x100, 0xE3, 0);
    if (t == 0x11C) {
        s = SquareRoot0_v3(D_800E9780[n]) << 12;
        if (s <= 0x44443) {
            s -= 0x44444;
        }
        p->unk2C = p->speed = s / 16;
        p->accel = -0x1000;
        lim = 0x51EB8;
        lo = -0x51EB8;
        p->spin = p->heading = D_800F9560[n];
    } else {
        s = SquareRoot0_v3(D_800E9780[n]) << 12;
        if (s <= 0x44443) {
            s -= 0x44444;
        }
        p->accel = -0x1000;
        p->unk2C = p->speed = s / 26;
        lim = 0xA3D70;
        lo = -0x51EB8;
        p->spin = p->heading = D_800F9560[n];
    }
    done = 0;
    flag = 0;
    while (!(p->unk70 & 0x80)) {
        if (done == 0 && D_800F0F42 == 0x17 && (p->unkBE != 0 || D_800E9780[n] < 0x2341)) {
            f = p->unk88;
            f += p->unk73 >> 1;
            h = f->h2;
            b = D_800F7D28;
            v = -p->z - (h << 12) - b[23].z;
            if (lo < v && v < lim) {
                w = (func_80074FF8() + 0x100) * 4;
                if (b[23].speed < 0x32000) {
                    h = 0x32000;
                    b[23].speed = h;
                }
                func_80045C30(id);
                func_8004FDCC(p, n, w, 0, 0);
                r = func_8001C828(p);
                if (r < 4) {
                    r = 4;
                }
p->accel = -(p->speed / (u8)(r >> 1)); done = 1; flag = 1;            }
        }
        if (flag == 0 && p->unk73 >= 0x18) {
            r = func_8001C828(p);
            if (r < 4) {
                r = 4;
            }
p->accel = -(p->speed / (u8)(r >> 1)); flag = 1;        }
        func_800149AC(1);
    }
    p->accel = 0;
    p->speed = 0;
    func_8001C598(p, n, 0, 0x100, 0xE3, 0);
    func_8002E960(n);
}
