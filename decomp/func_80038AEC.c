/* pass_receiver_wait_and_meet - Behaviour 6: the team-mate a pass is meant for gets ready (runs on toward the goal, or slows down and turns to the ball), then, once the pass is played, goes to where the ball will arrive and takes it, going back to normal play if somebody else gets it first. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s8 kind; u8 b1; u8 b2; u8 pl; u8 b4; u8 b5; } T;
typedef struct {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x2C - 0x20];
    s32 unk2C;
    s32 speed;
    s32 accel;
    s32 unk38;
    u8  pad3C[0x54 - 0x3C];
    s32 unk54;
    u8  pad58[0x6C - 0x58];
    u16 unk6C;
    u16 unk6E;
    u8  pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
    u8  pad82[0xD1 - 0x82];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;
typedef struct { s32 x, y; } Pos2;

extern T D_80102850[];
extern s16 D_800F9560[];
extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u16 D_800FB536;

s32 func_8002EA64(u16 *);
s32 func_80038660(void *);
s32 func_800389EC(u16 *, u8);
void func_8004871C(void *, u8);
u32 func_8004B600();
s16 func_8004B834(void *, u8);
void func_8004B974(void *, u8);
u8 func_8004E038(void *, s8);
void func_8004E264(u16 *, unsigned int);
s32 func_8004E420(u8);
void func_8001C3F0();
void func_800149AC();
int func_80038784();

void func_80038AEC(Obj *o, u8 id) {
    Pos2 pos;
    u8 side;
    u8 n;
    s32 r;
    u16 k;
    u8 c;

    side = id >= 11;
    D_80102850[n = side].b4 = 1;
    if (D_80102850[n].kind == 1) {
        if (func_80038660(o) == -1) {
            o->spin = o->unk80 = func_8004B834(o, id);
            o->speed = o->unk38;
            o->unk2C = o->unk54;
            o->accel = (o->unk54 - o->unk38) / 3;
            func_8001C3F0(o, id, 0x38, 0x1C5, 0xE3, 12);
        } else {
            o->spin = o->unk80 = func_8004B834(o, id);
            o->unk2C = o->unk54;
            o->accel = (o->unk54 - o->speed) / 3;
            if ((o->unk6E & 0xFFFE) != 0x38) {
                func_8001C3F0(o, id, 0x38, 0x1C5, 0xE3, func_8004E038(o, 0));
            }
        }
    } else {
        if (func_80038660(o) == 0) {
            o->accel = -(o->speed / 8);
            k = 0;
            while (k < 8 && func_8004E420(id) != -1) {
                func_800149AC(1);
                k++;
            }
            o->spin = D_800F9560[id];
            func_8004B974(o, id);
        }
    }
    o->unk7E = 0xAA;
    o->heading = o->spin;
    while (func_8004E420(id) == 0) {
        if (D_80102850[side].b2 != D_800F0F42) {
            goto end;
        }
        if (D_800FB536 == 9 && id != D_80102850[side].pl) {
            goto end;
        }
        func_800149AC(1);
    }
    if (D_800FB536 == 9 && id != D_80102850[side].pl) {
        goto end;
    }
    c = D_80102850[side].b2;
    if (D_800F7C71 != c) {
        goto end;
    }
    if (D_800F0F42 != 0x17) {
        goto end;
    }
    if (D_800F0EE5 != 0x17) {
        goto end;
    }
retry:
    if (D_800F7D28[23].kick != 0x6A) {
        func_8004871C(o, id);
    }
    r = func_80038784(o, id, 2);
    if (r == 0) {
        pos.x = o->x;
        pos.y = o->y;
    }
    n = (u8)(*(u8 *)&D_800F7D28[23].unk6C + 5);
    for (k = 0; k < n; k++) {
        if (r == 0) {
            if (func_8004B600(o, pos.x, pos.y) >= 0xB65) {
                goto retry;
            }
        }
        if (func_800389EC((u16 *)o, id) == 1) {
            break;
        }
        if (o->action == 0x19) {
            break;
        }
        if (D_800F0F42 != 0x17 || c != D_800F7C71) {
            func_8004E264((u16 *)o, id);
            break;
        }
        if (r == 1) {
            o->heading = o->spin = D_800F9560[id];
        }
        func_800149AC(1);
    }
    if (k == n) {
        o->heading = o->spin = D_800F9560[id];
    }
end:
    while (func_8002EA64((u16 *)o) != 1) {
        func_800149AC(1);
    }
}
