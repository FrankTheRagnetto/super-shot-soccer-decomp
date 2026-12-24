/* player_stumble - Makes a player stumble (two animations, slowing down) after a special shot's ball bounces off him, then he plays on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 pad02[0x30 - 2]; s32 speed; s32 accel; u8 pad38[0x100 - 0x38];
} Obj;
extern u8 D_800E9612;
extern u8 D_800E9613;
void func_8001C3F0(Obj *, u8, s32, s32, s32, s32);
void func_800149AC(s32);
void func_8004DD58(Obj *);
void func_8001C704(Obj *, u8, s32, s32, s32, s32);
void func_8004E264(Obj *, u8);

void func_80036888(Obj *obj, u8 id, u8 kind, s32 a)
{
    s32 b;
    s32 c;

    obj->flags |= 0x2000;
    if (id < 11) {
        D_800E9612 = 8;
    } else {
        D_800E9613 = 8;
    }
    switch (kind) {
    case 4:
        a = 0x16;
        c = 0x110;
        b = 0;
        obj->speed >>= 1;
        break;
    case 5:
        a = 0xFE;
        c = 0x110;
        b = 4;
        break;
    }
    func_8001C3F0(obj, id, a, 0x100, 0xE3, b);
    func_800149AC(1);
    obj->accel = -(obj->speed / 12);
    func_8004DD58(obj);
    func_8001C704(obj, id, c, 0x100, 0xE3, 0);
    func_8004DD58(obj);
    obj->flags &= ~0x2000;
    func_8004E264(obj, id);
}
