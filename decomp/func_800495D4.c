/* special_steer_run - Special kind 12: the player runs with the ball in special mode and keeps steering, with the pad if human or toward the goal if computer, until the special ends. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8 pad04[0x80 - 0x04];
    s16 unk80;
    u8 pad82[0xC9 - 0x82];
    s8 unkC9;
    u8 padCA[0xD1 - 0xCA];
    u8 kick;
    u8 padD2[0x100 - 0xD2];
} Obj;

void func_80049748();
void func_8002E9C0();
void func_800459B8();
void func_8004EF9C();
int func_8004B7AC();
int func_8004C9E4();
void func_800149AC();
s16 func_8004B834();
int func_80026070();
int func_800417E0();
void func_80045ADC();

void func_800495D4(Obj *obj, u8 side, u8 kick) {
    s16 v;
    u16 flags;
    s32 pad;

    obj->kick = kick;
    obj->unk02 = 0x1C;
    func_8002E9C0(func_80049748, obj, side);
    func_800459B8(side, kick);
    func_8004EF9C(obj, side, 0, 3);
    flags = obj->flags;
    obj->unkC9 = 2;
    if (flags & 4) {
        pad = flags & 3;
        while (kick == obj->kick || obj->unk02 == 0x1C) {
            s32 r = func_8004B7AC(pad);
            if (r > 0) {
                obj->unk80 = func_8004C9E4(obj->unk80, r, 0x38);
            }
            func_800149AC(1);
        }
    } else {
        while (kick == obj->kick) {
            v = func_8004B834(obj, side);
            if (func_80026070(side) == 0) {
                v = -v;
            }
            obj->unk80 = func_8004C9E4(obj->unk80, func_800417E0(obj, side, v), 0x38);
            func_800149AC(1);
        }
    }
    func_80045ADC(side);
    obj->kick = 0x6A;
}
