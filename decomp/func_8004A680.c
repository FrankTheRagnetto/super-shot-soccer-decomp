/* special21_sliding_tackle - Special kind 21 (without the ball): after a short run-up the player throws himself in a very fast tackle, aimed at where the ball carrier will be and correcting his course, trying to win the ball. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u16 D_800F9560[];
void player_task_restart(u8);
void ball_foot_holder_set(s32, u8);
void tackle_foot_mark_clear_if(u8);
void special_shot_finish(u8);
u16 angle_diff(s16, s16);
void anim_wait_end(void *);
int player_anim_start_turned();
int player_anim_start_add_turn();
void task_sleep();
s16 intercept_heading_get();
int slide_tackle_contact_step();

typedef struct {
    u16 flags;  /* 0x00 */
    u8 pad2[2];
    s16 h4;     /* 0x04 */
    s16 h6;     /* 0x06 */
    u8 pad8[0x24];
    s32 w2C;    /* 0x2C */
    s32 w30;    /* 0x30 */
    s32 w34;    /* 0x34 */
    u8 pad38[0x3B];
    u8 b73;     /* 0x73 */
    s16 h74;    /* 0x74 */
} Obj;

void special21_sliding_tackle(Obj *p, u8 id)
{
    u16 a = 0;
    s32 i;
    s32 done;
    s16 ang;
    s16 d;
    u8 who;

    player_anim_start_turned(p, id, 0x38, 0, 0xE3, 0);
    for (i = 0; i < 15; i++) {
        a += 0x44;
        p->h74 = a;
        p->h6 = D_800F9560[id];
        task_sleep(1);
    }
    p->w34 = 0xA000;
    p->w2C = 0x60000;
    p->w30 = 0x1E000;
    ang = intercept_heading_get(p, D_800F0F42, 0x1E000, 0xA000, 0x60000, 0x1B4E8, 0x14);
    p->h4 = p->h6 = ang;
    p->flags |= 0x4000;
    player_anim_start_turned(p, id, 0xE0, 0x100, 0xE3, 0);
    ball_foot_holder_set(id, 1);
    who = D_800F0EE5;
    done = 0;
    for (i = 0; i < 15; i++) {
        task_sleep(1);
        if (done == 0) {
            if (D_800F0F42 < 0x17) {
                ang = intercept_heading_get(p, D_800F0F42, p->w30, 0, 0x60000, 0x1B4E8, 0x14);
                d = angle_diff(ang, p->h6);
            }
            if (d < 0x400) {
                p->h4 = p->h6 = ang;
            }
            done = slide_tackle_contact_step(p, id, 0xE0, 0, who);
        }
        if (i == 10) {
            p->h74 = 0x60;
        }
    }
    p->w34 = -(p->w30 / 7);
    while (p->b73 < 0xF) {
        if (p->w30 > 0x2000 && done == 0) {
            done = slide_tackle_contact_step(p, id, 0xE0, 0, who);
        }
        task_sleep(1);
    }
    p->w34 = 0;
    p->w30 = 0;
    p->h74 = 0x100;
    tackle_foot_mark_clear_if(id);
    p->flags &= 0xBFFF;
    special_shot_finish(id);
    anim_wait_end(p);
    player_anim_start_add_turn(p, id, 0, 0x100, 0xE3, 0);
    player_task_restart(id);
}
