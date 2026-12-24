/* camera_follow_update - Each frame moves the scripted camera after the object it follows (a player, or the ball/free path) and updates the view. (name and description are a best reading, not yet confirmed) */
typedef unsigned char u8;
typedef int s32;

typedef struct Obj {
    u8  pad00[0x18];
    s32 x;
    s32 y;
    s32 z;
    u8  pad24[0x100 - 0x24];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_801029A0;
extern u8 D_8010297E;
extern s32 D_801028B0[3];
extern s32 D_801028C0[3];
extern s32 D_80102988[3];
extern s32 D_801028D8[3];
extern s32 D_801028F0[3];
extern s32 D_80102920[3];
extern u8 D_80102906;
extern u8 D_801028EE;

void func_800785E4(s32);
void func_800781C4(s32 *, s32 *, s32 *, s32 *, s32);
void func_80078AC0(void);
void func_80078808(u8, u8);
void func_80078448(void);

void func_80077E8C(void)
{
    func_800785E4(D_801029A0);
    if (D_8010297E >= 0x17) {
        D_801028C0[0] += D_80102988[0];
        D_801028C0[1] += D_80102988[1];
        D_801028C0[2] += D_80102988[2];
        func_800781C4(&D_801028B0[0], &D_801028D8[0], &D_801028F0[0], &D_80102920[0], 0x80);
        func_800781C4(&D_801028B0[1], &D_801028D8[1], &D_801028F0[1], &D_80102920[1], 0x40);
        func_800781C4(&D_801028B0[2], &D_801028D8[2], &D_801028F0[2], &D_80102920[2], 0x20);
    } else {
        D_801028B0[0] = D_800F7D28[D_8010297E].x;
        D_801028B0[1] = -0x88888 - D_800F7D28[D_8010297E].z;
        D_801028B0[2] = D_800F7D28[D_8010297E].y;
    }
    func_80078AC0();
    func_80078808(D_80102906, D_801028EE);
    func_80078448();
}
