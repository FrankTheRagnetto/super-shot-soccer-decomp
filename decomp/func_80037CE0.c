/* player_idle_until_situation_changes - Keeps a player standing on his spot until his situation (distance and direction to his target) changes, checking again after a random reaction time that is longer when the ball is far away. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct { u8 pad[2]; u8 a; u8 b; } Thing;

extern u32 D_800E9780[24];
extern s32 func_8004B55C(Thing *);
extern s32 func_8004B598(Thing *);
extern u16 func_80036AC0(Thing *, u8, s32, s32);
extern s32 func_80074FF8(void);
extern void func_800149AC(s32);

void func_80037CE0(Thing *obj, u8 who, u8 delay, u16 want)
{
    s32 i;
    u8 cnt;
    u8 reset;
    s32 p;

    func_8004B55C(obj);
    for (i = 0; i < delay; ) {
        func_800149AC(1);
        i++;
        if (obj->a != obj->b) {
            return;
        }
    }
    if (D_800E9780[who] <= 0xFFE000) {
        reset = (func_80074FF8() & 0xF) + 1;
    } else {
        reset = (func_80074FF8() & 0x1F) + 7;
    }
    cnt = reset;
    while ((--cnt != 0xFF
            || (cnt = reset, p = func_8004B55C(obj),
                func_80036AC0(obj, who, p, func_8004B598(obj)) == want))
           && obj->a == obj->b) {
        func_800149AC(1);
    }
}
