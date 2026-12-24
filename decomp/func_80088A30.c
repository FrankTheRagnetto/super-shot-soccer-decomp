/* sub_notice_draw - Shows the waiting substitution notices one at a time for 60 frames each: the team's name, the player going off and the player coming on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u32 length; u32 org; u32 offset; u32 point; u32 tag; } GsOT;
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    u8 count;
    u8 timer;
    u8 a[6];
    u8 b[6];
    u8 c[6];
} Banner;

extern Banner D_80102C80;
extern u16 D_800E971C;
extern u16 D_800E971E;
extern s32 D_800E9628;
extern GsOT D_800ECDD0[];
extern GsSPRITE D_800DCEB8[];

int func_80086F40();
int func_800AB668();
int func_80079BAC();
void func_80075374();

void func_80088A30(void) {
    s32 i;
    u16 team;

    if (D_80102C80.count != 0) {
        if (D_80102C80.a[0] == 0) {
            team = D_800E971C;
        } else {
            team = D_800E971E;
        }
        func_80086F40(team, -0x10, -0x64);
        i = 0;
        do {
            *(GsSPRITE *)0x1F800000 = D_800DCEB8[i + 0x12];
            func_800AB668((GsSPRITE *)0x1F800000, &D_800ECDD0[D_800E9628], 3);
            i++;
        } while (i < 3);
        func_80075374(&D_800ECDD0[D_800E9628], 2, 0x18, -0x51, func_80079BAC(D_80102C80.a[0], D_80102C80.b[0]), 0x80, 0x80, 0x80);
        func_80075374(&D_800ECDD0[D_800E9628], 2, -0x10, -0x41, func_80079BAC(D_80102C80.a[0], D_80102C80.c[0]), 0x80, 0x80, 0x80);
        D_80102C80.timer--;
        if (D_80102C80.timer == 0) {
            if (D_80102C80.count >= 2) {
                for (i = 0; i < D_80102C80.count - 1; i++) {
                    D_80102C80.b[i] = D_80102C80.b[i + 1];
                    D_80102C80.c[i] = D_80102C80.c[i + 1];
                    D_80102C80.a[i] = D_80102C80.a[i + 1];
                }
            }
            D_80102C80.timer = 0x3C;
            D_80102C80.count--;
        }
    }
}
