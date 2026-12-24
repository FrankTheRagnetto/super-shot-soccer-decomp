/* kickoff_take - Behaviour 1: the player taking the kick-off stands at the centre spot, waits for the go-ahead and passes to his partner when the human presses a kick button (or by himself after about 150 frames); a computer player does it after a short random wait. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u16 flags; u16 u2; u16 h4; u16 h6; u16 h8; u16 hA; u8 pC[0xC];
    s32 x18; s32 x1C; u8 p20[0x6C]; s32 x8C; s32 x90;
} Obj;
extern u16 D_800F9560[], D_800F77C4[], D_800F7910[], D_800F7D0C[], D_800F0FB0[];
extern u8 D_800F0EE5, D_800F0F42;
extern u8 D_800EC58E;
extern s8 D_800ECDC8;
u8 player_attack_dir(short);
s32 player_action_changed(Obj *);
void player_pass_to_teammate();
u8 rand_below(u8);
void task_sleep();

void kickoff_take(Obj *o, u8 n) {
    s32 v;
    u16 i;
    s32 k;

    if (player_attack_dir(n) == 0) v = 0x28F5C;
    else v = 0xFFFD70A4;
    task_sleep(2);
    o->x18 = o->x8C = v;
    o->x1C = o->x90 = 0;
    task_sleep(2);
    o->x18 = o->x8C = v;
    o->x1C = o->x90 = 0;
    o->h4 = o->h6 = o->hA = D_800F9560[n];
    D_800F0EE5 = D_800F0F42 = n;
    while (D_800ECDC8 != 1) task_sleep(1);
    if (o->flags & 4) {
        k = o->flags & 3;
        for (i = 0; i < 0x96; i++) {
            if ((D_800F77C4[k] | D_800F7910[k] | D_800F7D0C[k]) & D_800F0FB0[k]) break;
            task_sleep(1);
        }
    } else {
        task_sleep(rand_below(0xC) + 0xC);
    }
    player_pass_to_teammate(o, n, D_800EC58E);
    task_sleep(8);
    while (player_action_changed(o) != 1) task_sleep(1);
}
