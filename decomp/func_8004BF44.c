/* player_kick_charged - If the player has the ball he kicks it with the power charged by holding (or, at a throw-in, mashing) the button, in one of five styles. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 pad02[0xC0 - 2]; u8 shot_power; u8 padC1[0x100 - 0xC1];
} Obj;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9624;
void func_8004EF9C(Obj *, u8, s32, s32);
void func_8002E9EC(s32, u8, s32);
void func_8007BC54(Obj *, u8, s16, u8, s32);
void func_8007C048(u8, s16, u8);
void func_8007BF9C(u8, s16, u8);
void func_8007B2F0(u8, s16, u8);

void func_8004BF44(Obj *obj, u8 id, s16 arg2, u16 kind)
{
    if (D_800F0F42 == id) {
        D_800F7C71 = id;
        func_8004EF9C(obj, id, 1, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        func_8002E9EC(3, id, 0);
        switch (kind) {
        case 0:
            func_8007BC54(obj, id, arg2, obj->shot_power, 1);
            break;
        case 1:
            func_8007C048(id, arg2, obj->shot_power);
            break;
        case 2:
            func_8007BF9C(id, arg2, obj->shot_power);
            break;
        case 3:
            func_8007BC54(obj, id, arg2, obj->shot_power, 0);
            break;
        case 4:
            func_8007B2F0(id, arg2, obj->shot_power);
            break;
        }
    }
}
