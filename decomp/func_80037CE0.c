/* player_idle_until_situation_changes - Keeps a player standing on his spot until his situation (distance and direction to his target) changes, checking again after a random reaction time that is longer when the ball is far away. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { u8 pad[2]; u8 a; u8 b; } Thing;

extern u32 D_800E9780[24];
extern s32 obj_dist2_to_target(Thing *);
extern s32 angle_from_anchor(Thing *);
extern u16 move_situation_class(Thing *, u8, s32, s32);
extern s32 rand_byte(void);
extern void task_sleep(s32);

void player_idle_until_situation_changes(Thing *obj, u8 who, u8 delay, u16 want)
{
    s32 i;
    u8 cnt;
    u8 reset;
    s32 p;

    obj_dist2_to_target(obj);
    for (i = 0; i < delay; ) {
        task_sleep(1);
        i++;
        if (obj->a != obj->b) {
            return;
        }
    }
    if (D_800E9780[who] <= 0xFFE000) {
        reset = (rand_byte() & 0xF) + 1;
    } else {
        reset = (rand_byte() & 0x1F) + 7;
    }
    cnt = reset;
    while ((--cnt != 0xFF
            || (cnt = reset, p = obj_dist2_to_target(obj),
                move_situation_class(obj, who, p, angle_from_anchor(obj)) == want))
           && obj->a == obj->b) {
        task_sleep(1);
    }
}
