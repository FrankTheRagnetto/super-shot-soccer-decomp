/* special_keeper_wall_stance - Special kind 31: the team's own goalkeeper takes a blocking stance and stands still for up to about 5 seconds while the special lasts. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u8 pad[0x28]; int x30; int x34; } S;
extern u16 D_800F9560[];
extern u8 D_800FC374[];
void obj_anim_change(S *, u8, int, int, int, int);
void task_sleep(int);
void player_task_restart(u8);
void special_keeper_wall_stance(S *s, u8 n) {
    int i;
    int team;
    u16 v;
    s->x34 = 0;
    s->x30 = 0;
    s->f0 &= 0xF7FF;
    obj_anim_change(s, n, 0x1B4, 0x100, 0xE3, 0);
    team = n >= 11;
    v = D_800F9560[n];
    s->x34 = 0;
    s->x30 = 0;
    s->f6 = v;
    i = 0;
    if (D_800FC374[team * 3] == 0x1F) {
        do {
            task_sleep(1);
            i++;
            if (i >= 0x125) break;
            s->x34 = 0;
            s->x30 = 0;
        } while (D_800FC374[team * 3] == 0x1F);
    }
    player_task_restart(n);
}
