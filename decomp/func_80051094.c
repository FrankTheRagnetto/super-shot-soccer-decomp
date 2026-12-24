/* obj_brake_and_wait - At the end of a trap move slows the player down (sharply, or just down to a cap) and waits a few frames. */
typedef int s32; typedef unsigned char u8;
typedef struct { char pad[0x2C]; s32 a; s32 b; s32 c; } O;
s32 fixed_mul(s32, s32);
void task_sleep(s32);
void obj_brake_and_wait(O *arg0, s32 arg1, u8 arg2, u8 arg3) {
    s32 v;
    if (arg3 == 1) {
        arg0->b = fixed_mul(arg0->b, 0xB33);
        arg0->c = -(arg0->b / arg2);
    } else {
        v = fixed_mul(arg0->a, 0xCCC);
        if (v < arg0->b) {
            arg0->b = v;
        }
    }
    task_sleep(arg2);
}
