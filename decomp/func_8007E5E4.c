/* object_ground_bounce - Handles the ball touching the ground: it bounces up lower and slower each time, then stops bouncing and rolls to a halt, and its next landing spot is updated. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin;
    u8 pad08[0x18 - 0x08];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x6C - 0x38];
    u16 unk6C;
    u8 pad6E[0x8C - 0x6E];
    s32 unk8C; s32 unk90;
} Obj;

int func_80075D48(int, int);
int func_80075D9C(int, int);
int rsin(int);
int rcos_v3(int);

void func_8007E5E4(Obj *o) {
    int m;
    int t;

    if (o->vz < -0x3000) {
        o->vz = -func_80075D48(o->vz, 0x947);
        if (o->vz < 0x3000) {
            o->vz = 0;
        }
        o->speed = func_80075D48(o->speed, 0xC00);
        if (o->unk6C != 0) {
            return;
        }
        o->unk6C = func_80075D9C(o->vz, o->gravity) << 1;
        if (o->accel == 0) {
            m = o->speed * o->unk6C;
        } else {
            t = func_80075D9C(o->speed, o->accel);
            if (t < o->unk6C) {
                int s = o->speed; m = (o->accel + s) * t;
            } else {
                int s = o->speed; m = (o->accel + s) * o->unk6C;
            }
        }
        o->unk8C = o->x - func_80075D48(rsin(o->heading), m);
        o->unk90 = o->y - func_80075D48(rcos_v3(o->heading), m);
    } else {
        o->vz = 0;
        if (o->accel == 0) {
            o->speed = func_80075D48(o->speed, 0xF85);
        }
        o->unk8C = o->x;
        o->unk90 = o->y;
    }
}
