/* control_setup_kickoff - Before a kick-off, makes sure each team's selected player is the right one and wired to its controller, and switches the automatic player-switching off until play starts. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;

typedef struct Obj {
    u16 flags;
    u8 pad[0xFE];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0EE5;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u8 D_8010284C;
extern s16 D_8010284A;
extern s16 D_80102848;

extern void func_80073A7C(void);
extern void func_80073AA8(void);
extern void func_8007219C(void);
extern void func_800721C4(void);
extern void func_800147A8(int);

void func_80072004(s8 arg0)
{
    if (D_800E974C != D_800F0EE5) {
        func_80073A7C();
    }
    if (D_800F955C != -1) {
        D_800F7D28[D_800E974C].flags &= 0xFFF8;
        D_800F7D28[D_800E974C].flags |= (s8)(D_800F955C | 4);
    }
    if (D_800E974D != D_800F0EE5) {
        func_80073AA8();
    }
    if (D_800F955D != -1) {
        D_800F7D28[D_800E974D].flags &= 0xFFF8;
        D_800F7D28[D_800E974D].flags |= (s8)(D_800F955D | 4);
    }
    D_8010284C = 0;
    if (arg0 == 1) {
        func_8007219C();
        func_800721C4();
    } else {
        func_800147A8(0xC);
        func_800147A8(0xD);
    }
    D_80102848 = D_8010284A = 0x1F;
}
