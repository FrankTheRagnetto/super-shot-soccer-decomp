/* special_shot_finish - Ends a team's special shot: if its effect was still on, starts the follow-up effect when that shot has one, then clears the marks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, b, c; } Tri;
extern Tri D_800FC374[2];
extern u8 D_800D16C4[];
void D_800515CC(void);
int task_is_active(int);
void player_stats_boost(int, int);
void camera_blend_timer_clear(void);
void task_start_arg3(void *, int, int, int, int);
void task_kill(int);
void special_palette_restore(void);

void special_shot_finish(u8 p)
{
    s32 slot;
    s32 slot2;
    s32 side;
    s32 r;
    s32 c;

    if (p < 11) {
        slot = 10;
        slot2 = 14;
        side = 0;
    } else {
        slot = 11;
        slot2 = 15;
        side = 1;
    }
    if (D_800FC374[side].a != 0x20) {
        r = task_is_active(slot);
        if (r == 1) {
            player_stats_boost(p, 0x1000);
            camera_blend_timer_clear();
            c = D_800FC374[side].c;
            if (D_800D16C4[c / 3] != 0xFF) {
                task_start_arg3(D_800515CC, slot, p, c, r);
            }
        }
        D_800FC374[side].a = 0x6A;
        D_800FC374[side].c = 0x6A;
        task_kill(slot2);
    }
    special_palette_restore();
}
