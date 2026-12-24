/* run_turnaround - Makes a running player brake, play the turning animation to the side of the new direction, then speed off the new way (used when the player in control asks to go back the way he came). */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u8  pad0E[0x2C - 0x0E];
    s32 unk2C;
    s32 speed;
    s32 accel;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    u8  pad44[0x70 - 0x44];
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    u8  pad74[0x80 - 0x74];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;

extern s16 D_800F9560[24];

s32 func_80075D48(s32, s32);
s32 func_8004CB70(s32, s32);
void func_8001C3F0(Obj *, u8, s32, s32, s32, s32);
void func_800149AC(s32);

void func_80033510(Obj *obj, u8 i)
{
    s16 h;
    s32 v;

    h = obj->unk80;
    obj->unk2C = obj->unk40;
    v = func_80075D48(obj->speed, 0xC00);
    obj->speed = v;
    obj->heading = obj->unk0A;
    obj->accel = -(v / 3);
    if (func_8004CB70(D_800F9560[i], h) > 0) {
        obj->spin -= 0x400;
        func_8001C3F0(obj, i, 0x76, 0x200, 0xAA, 0);
    } else {
        obj->spin += 0x400;
        func_8001C3F0(obj, i, 0x76, 0x200, 0xAA, 1);
    }
    while (obj->unk73 < 5) {
        if (obj->unk02 != obj->action) {
            return;
        }
        func_800149AC(1);
    }
    obj->heading = h;
    obj->spin = h;
    obj->accel = obj->unk3C;
    obj->unk2C = obj->unk40;
    while (!(obj->unk70 & 0x80)) {
        if (obj->unk02 != obj->action) {
            return;
        }
        func_800149AC(1);
    }
    obj->heading = h;
    obj->spin = h;
    obj->unk0C = 0;
}
