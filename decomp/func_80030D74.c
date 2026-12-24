/* dribble_stand_shield_ball - When the player in control has the ball and gives no direction, he stands still with it at his feet, and if an opponent comes up close behind him he holds him off with his body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];

int func_8004CD60();
int func_80030B24();
int func_8004CB38();
int func_80030D10();
int func_8004B708();
int func_8004CAC8();
void func_8004B680();
void func_8001C3B0();
void func_800149AC();

void func_80030D74(Obj *obj, u8 arg1) {
    s32 idx;
    s32 n;
    s32 t;
    s16 a;

    obj->accel = 0;
    obj->speed = 0;
    func_8004CD60(obj, arg1, 0x28F5C, obj->unk0A);
    n = 0x14;
    idx = func_80030B24(obj, arg1);
    if (idx != 0x1F) {
        if ((s16)func_8004CB38(obj->unk0A, D_800F9560[idx]) < 0x300 && func_80030D10(idx, 1) == 1) {
            if ((u32)func_8004CB38(obj->unk0A, D_800F7D28[idx].heading) < 0x400) {
                D_800F7D28[idx].speed = 0;
                t = func_8004B708(obj, idx);
                a = obj->unk0A + 0x800;
                func_8004B680(obj, func_8004CAC8(t, a, 8), 0x51EB8, &D_800F7D28[idx].x);
                n = 0xA;
            }
        }
    }
    func_8001C3B0(obj, arg1, n, 0x100, 0xE3, 0);
    func_800149AC(1);
}
