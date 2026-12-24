/* special_charge_knockdown - Special kind 15: the player bursts forward with the ball, and for about half a second everyone close to him (except goalkeepers) is knocked over. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8 pad00[0x30];
    s32 speed;   /* 0x30 */
    s32 accel;   /* 0x34 */
    u8 pad38[0xBF - 0x38];
    u8 unkBF;
    u8 padC0[0xD1 - 0xC0];
    u8 kick;     /* 0xD1 */
    u8 padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern int player_reach_ball_for_kick(Obj *, u8, s32);
extern void player_task_restart(u8);
extern void ball_stop_if_owner(u8);
extern void special_shot_start(u8, u8);
extern s32 SquareRoot0_v3(s32);
extern void player_anim_start_turned(Obj *, u8, s32, s32, s32, s32);
extern void anim_wait_end(Obj *);
extern void task_start_arg2(void *, s32, u8, u8);
extern void task_sleep(s32);
extern void special15_charge_knock_loop(void);

void special_charge_knockdown(Obj *obj, u8 idx)
{
    u8 kick;
    s32 v;
    s32 pri;
    s32 t;
    s32 unused[4];

    kick = obj->kick;
    if (player_reach_ball_for_kick(obj, idx, 0xB64) == -1) {
        obj->kick = 0x6A;
        player_task_restart(idx);
        return;
    }
    ball_stop_if_owner(idx);
    special_shot_start(idx, kick);
    v = (SquareRoot0_v3(D_800E9780[idx]) << 12) - 0x28F5C;
    if (v < 0) {
        v = 0;
    }
    t = v / 4;
    obj->speed = t;
    obj->accel = -(t / 8);
    D_800F7D28[23].speed = t;
    D_800F7D28[23].accel = obj->accel;
    player_anim_start_turned(obj, idx, 0xDA, 0x100, 0x71, 0);
    anim_wait_end(obj);
    pri = 0xF;
    obj->accel = 0;
    obj->speed = 0;
    obj->unkBF = 1;
    if (idx < 0xB) {
        pri = 0xE;
    }
    task_start_arg2(special15_charge_knock_loop, pri, idx, kick);
    task_sleep(0x24);
    player_task_restart(idx);
}
