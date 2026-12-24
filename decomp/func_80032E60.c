/* dash_cut_back - When the player in control without the ball holds dash back the way he came, he slows, plants a side step a quarter turn round and sprints off the new way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x54 - 0x38];
    s32 unk54;
    u8 pad58[0x7E - 0x58];
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x100 - 0x82];
} Obj;
extern s16 D_800F9560[24];
int func_8004CB70(int, int);
void func_8001C3F0(Obj *, int, int, int, int, int);
void func_8004DDB0(Obj *, int);
void func_8004DD58(Obj *);
void func_80033D94(Obj *, int, int, int, int, int, int);

void func_80032E60(Obj *o, u8 idx)
{
    s16 ang;

    ang = o->unk80;
    o->unk2C = o->unk54;
    o->accel = -(o->speed / 8);
    o->heading = o->unk0A;
    if (func_8004CB70(D_800F9560[idx], ang) > 0) {
        o->spin = o->unk0A - 0x400;
        func_8001C3F0(o, idx, 0x78, 0x133, 0xAA, 0);
    } else {
        o->spin = o->unk0A + 0x400;
        func_8001C3F0(o, idx, 0x78, 0x133, 0xAA, 1);
    }
    func_8004DDB0(o, 0xA);
    o->unk7E = 0x38;
    o->heading = ang;
    o->spin = ang;
    o->accel = 0x3000;
    o->unk2C = o->unk54;
    func_8004DDB0(o, 0xE);
    o->unk7E = 0xAA;
    func_8004DD58(o);
    func_80033D94(o, idx, o->unk80, 0x38, 0x1D9, 4, 0xFF);
}
