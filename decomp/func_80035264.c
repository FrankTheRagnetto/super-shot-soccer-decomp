/* player_slide_tackle_task - A sliding tackle: the defender throws himself along the ground toward the ball carrier, a short slide when close or a long one from further away, and may take the ball or bring him down. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;      /* 0x00 */
    u8 pad2[2];
    s16 unk4;       /* 0x04 */
    s16 unk6;       /* 0x06 */
    u8 pad8[2];
    s16 unkA;       /* 0x0A */
    u8 padC[0x2C - 0xC];
    s32 unk2C;      /* 0x2C */
    s32 unk30;      /* 0x30 */
    s32 unk34;      /* 0x34 */
    u8 pad38[0x6E - 0x38];
    u16 unk6E;      /* 0x6E */
    u8 unk70;       /* 0x70 */
    u8 pad71[0x100 - 0x71];
} Obj;

extern u32 D_800E9780[];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern Obj D_800F7D28[];

void func_8002E960();
void func_8002EBDC();
void func_8002EC18();
int func_8004CB38();
u8 func_8004E1D0();
int func_80075D48();
int func_8004F280();
int func_80035A00();
void func_8001C3F0();
void func_8001C598();
void func_800149AC();

void func_80035264(Obj *arg0, u8 arg1) {
    s32 anim;
    s32 v30;
    s32 v2C;
    s32 n;
    s32 flag;
    s32 ok;
    s32 done;
    s32 i;
    s32 a;
    s32 v34;
    u16 f;
    u8 t;

    if (D_800E9780[arg1] <= 0x1C638) {
        anim = 0xDE;
        v30 = 0xA000;
        v34 = 0x6000;
        v2C = 0x1E000;
        n = 5;
    } else {
        anim = 0xE0;
        v30 = 0x1E000;
        v34 = 0x6000;
        v2C = 0x32000;
        n = 7;
    }
    flag = 0;
    arg0->unk34 = v34;
    arg0->unk2C = v2C;
    if (arg0->unk6E >= 0x24 && arg0->unk6E < 0x70) {
        flag = (u8)(func_8004E1D0(arg0) - 0xD) >= 0xA;
        arg0->unk30 = func_80075D48(arg0->unk30, 0x800);
    } else {
        arg0->unk30 = v30;
    }
    ok = 1;
    if (D_800E974C == D_800F0F42) {
        f = D_800F7D28[D_800E974C].flags & 0x400;
        ok = f == 0;
    }
    if (D_800E974D == D_800F0F42 && (D_800F7D28[D_800E974D].flags & 0x400)) {
        ok = 0;
    }
    if (!ok) {
        a = arg0->unk6;
    } else {
        a = func_8004F280(arg0, D_800F0F42, v30, 0x6000, v2C, 0x1B4E8, 0x14);
    }
    if ((s16)func_8004CB38(a, arg0->unkA) > 0x400) {
        a = arg0->unkA;
    }
    arg0->unk6 = a;
    arg0->unk4 = a;
    arg0->flags |= 0x4000;
    func_8001C3F0(arg0, arg1, anim, 0x100, 0xE3, flag);
    if (flag == 0) {
        func_8002EBDC(arg1, 1);
    } else {
        func_8002EBDC(arg1, 3);
    }
    done = 0;
    t = D_800F0EE5;
    for (i = 0; i < n; i++) {
        func_800149AC(1);
        if (done == 0) {
            done = func_80035A00(arg0, arg1, anim, 0, t);
        }
    }
    if (anim == 0xDE) {
        arg0->unk34 = 5 - arg0->unk30 / 10;
    } else {
        arg0->unk34 = 7 - arg0->unk30 / 14;
    }
    while (!(arg0->unk70 & 0x80)) {
        func_800149AC(1);
        if (arg0->unk30 > 0x2000 && done == 0) {
            done = func_80035A00(arg0, arg1, anim, 0, t);
        }
    }
    arg0->unk34 = 0;
    arg0->unk30 = 0;
    func_8001C598(arg0, arg1, 0, 0x100, 0xE3, 0);
    arg0->flags &= 0xBFFF;
    func_8002EC18(arg1);
    func_8002E960(arg1);
}
