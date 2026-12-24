/* camera_match_task - The normal match camera's never-ending job: every frame it follows the ball or the player who has it, eases distance, angle and pitch limits to the chosen view, looks ahead towards the attacked side and adds any shake. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { s32 x, y, z, x2, y2, z2, a, b; } S_VIEW;
typedef struct {
    s16 ang;        /* 0x00 */
    u16 proj;       /* 0x02 */
    s32 unk4;
    s32 div;        /* 0x08 */
    s32 base;       /* 0x0C */
    s32 dist;       /* 0x10 */
    s32 a;          /* 0x14 */
    s32 b;          /* 0x18 */
    s32 c;          /* 0x1C */
    s32 d;          /* 0x20 */
    s32 unk24;
    s32 zoom;       /* 0x28 */
    u8 pad2C[0x34 - 0x2C];
} Cam;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

extern Cam D_800DA284[];
extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern s32 D_800F0FA8;
extern S_VIEW D_800F7C98;
extern s16 D_800F958C;
extern s32 D_801028A8;
extern V3 D_801028B0;
extern V3 D_801028C0;
extern u8 D_801028E5;
extern u8 D_801028FC;
extern s32 D_80102908[4];
extern s32 D_8010293C;
extern S3 D_80102944;
extern V3 D_80102958;
extern s16 D_80102964;
extern s32 D_80102970;
extern s16 D_8010297C;
extern s32 D_80102980;
extern V3 D_80102988;
extern V3 D_801029A8;
extern S3 D_801029B8;

void func_800149AC(s32);
s32 func_800292D4(void);
s32 func_80075D48(s32, s32);
void func_80076C04(s32);
void func_800785E4(s32);
void func_80078808(s32, s32);
void func_800789D8(void);
void func_800AC268(s32);
s32 rsin();

void func_80076330(s32 arg0) {
    s32 dist;
    s32 ang;
    u16 n;
    s32 z;
    s32 v;
    s32 d;
    s32 e;
    s32 x;
    s32 y;
    s32 w;
    s32 lim;
    s32 t;

    D_8010293C = 0;
    func_800AC268(D_800F0FA8 = D_800DA284[D_801028FC].proj);
    func_80076C04(D_801028FC);
    D_801028E5 = 0x17;
    D_801029A8.y = 0;
    D_801029A8.x = 0;
    D_801029A8.z = 0;
    ang = D_800DA284[D_801028FC].ang;
    dist = D_800DA284[D_801028FC].dist;
    if (arg0 == 1) {
        D_801029B8.x = ang;
        D_801028A8 = dist + func_80075D48(0xF5C28, D_800DA284[D_801028FC].zoom);
        D_801029B8.y = 0;
    } else {
        D_801029B8.x &= 0xFFF;
        D_801029B8.y &= 0xFFF;
    }
    D_80102944.z = D_801029B8.z = 0;
    D_800F958C = 0;
    D_80102944.x = D_801029B8.x;
    D_8010297C = D_801029B8.x;
    D_80102944.y = D_801029B8.y;
    d = D_801028A8 / 10;
    e = -d;
    func_800785E4(0);
    if (func_800292D4() == 0) {
        D_80102988.x = e;
    } else {
        D_80102988.x = d;
    }
    n = 0;
    D_801028C0.x += D_80102988.x;
    func_800789D8();
    D_80102958.x = D_801028B0.x;
    D_80102958.y = D_801028B0.y;
    D_80102958.z = D_801028B0.z;
    while (1) {
        func_800785E4(0);
        z = D_800F7D28[23].z;
        if (z < 0xF5C28) {
            z = 0xF5C28;
        }
        v = func_80075D48(z, D_800DA284[D_801028FC].zoom);
        if (D_8010293C == 0) {
            {
                s32 k = dist + v;
                D_801028A8 = (D_801028A8 * 9 + k) / 10;
            }
            D_801029B8.x = (D_801029B8.x * 9 + ang) / 10;
            D_80102908[2] = (D_80102908[2] * 9 + D_800DA284[D_801028FC].c) / 10;
            D_80102908[3] = (D_80102908[3] * 9 + D_800DA284[D_801028FC].d) / 10;
            D_80102908[1] = (D_80102908[1] * 9 + D_800DA284[D_801028FC].a) / 10;
            D_80102908[0] = (D_80102908[0] * 9 + D_800DA284[D_801028FC].b) / 10;
            if ((D_801029B8.y & 0xFFF) > 0x800) {
                D_801029B8.y |= 0xF000;
            }
            D_801029B8.y = D_801029B8.y * 9 / 10;
        } else {
            D_8010293C--;
            D_801028A8 = (D_801028A8 * D_80102970 + D_80102980 + v) / (D_80102970 + 1);
            w = D_80102970;
            D_80102908[2] = (w * (s32)0xFEDDE000 + D_800DA284[D_801028FC].c) / (w + 1);
            D_80102908[3] = (w * 0x1222000 + D_800DA284[D_801028FC].d) / (w + 1);
            D_80102908[1] = (-(w * 0x1C00000) + D_800DA284[D_801028FC].a) / (w + 1);
            D_80102908[0] = (w * 0x1C00000 + D_800DA284[D_801028FC].b) / (w + 1);
            D_801029B8.x = (D_801029B8.x * w + D_8010297C) / (w + 1);
        }
        d = D_801028A8 / 10;
        e = -d;
        if (D_800F0F42 == 0x17) {
            x = D_800F7D28[23].x;
            y = D_800F7D28[23].y;
        } else {
            x = D_800F7D28[D_800F0F42].x;
            y = D_800F7D28[D_800F0F42].y;
        }
        v = 0;
        if (D_80102908[3] < y) {
            v = D_80102908[3] - y;
            v = func_80075D48(rsin(D_801029B8.y, D_80102908[3]), v);
        }
        if (func_800292D4() == 0) {
            if (D_80102908[0] < x) {
                v += x - D_80102908[0];
            }
            v += e;
            lim = D_80102988.x + (s32)0xFFFEC000;
            if (v < lim) {
                D_80102988.x = lim;
            } else {
                D_80102988.x = v;
            }
        } else {
            if (x < D_80102908[1]) {
                v += x - D_80102908[1];
            }
            v += d;
            lim = D_80102988.x + 0x14000;
            if (lim < v) {
                D_80102988.x = lim;
            } else {
                D_80102988.x = v;
            }
        }
        t = ((s32)0xFEDDE000 - y) / D_800DA284[D_801028FC].div;
        D_80102988.y = t + D_800DA284[D_801028FC].base;
        D_801028C0.x += D_80102988.x;
        D_801028C0.y += D_80102988.y;
        D_801028C0.z += D_80102988.z;
        func_800789D8();
        func_80078808(n, n);
        D_80102964 = -(D_80102964 << 12) / 0x1600;
        D_800F7C98.x2 += D_80102964;
        if (n < 12) {
            n++;
        }
        D_800F958C = 0;
        func_800149AC(1);
    }
}
