/* player_stumble - Makes a player stumble (two animations, slowing down) after a special shot's ball bounces off him, then he plays on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 pad02[0x30 - 2]; s32 speed; s32 accel; u8 pad38[0x100 - 0x38];
} Obj;
extern u8 D_800E9612;
extern u8 D_800E9613;
void player_anim_start_turned(Obj *, u8, s32, s32, s32, s32);
void task_sleep(s32);
void anim_wait_end(Obj *);
void player_anim_start(Obj *, u8, s32, s32, s32, s32);
void player_return_to_routine(Obj *, u8);

void player_stumble(Obj *obj, u8 id, u8 kind, s32 a)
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
    player_anim_start_turned(obj, id, a, 0x100, 0xE3, b);
    task_sleep(1);
    obj->accel = -(obj->speed / 12);
    anim_wait_end(obj);
    player_anim_start(obj, id, c, 0x100, 0xE3, 0);
    anim_wait_end(obj);
    obj->flags &= ~0x2000;
    player_return_to_routine(obj, id);
}
