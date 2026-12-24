/* team_stats_boost - Multiplies the abilities of a team's 10 outfield players on the pitch by a factor (x1.6 during a power-up, x1.0 to restore). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u16 f0; u8 pad[0x3E]; int x40; int x44; int x48; int x4C; int x50; int x54; int x58; int x5C; u8 pad2[0xA0]; } P;
typedef struct { int a; int b; int c; int d; } V;
extern P D_800F7D28[];
void player_speed_get_8f7c(V *, u8);
void player_dribble_chase_speed_get(V *, u8);
void player_speed_get(V *, u8);
void player_ball_speed_get(V *, u8);
int fixed_mul(int, int);
void team_stats_boost(u8 arg0, int arg1) {
    V v;
    int start;
    int i;
    P *p;
    start = 12;
    if (arg0 < 11) {
        start = 1;
    }
    p = &D_800F7D28[start];
    for (i = start; i < start + 10; i++, p++) {
        if (p->f0 & 0x8000) {
            player_speed_get_8f7c(&v, i);
            p->x40 = fixed_mul(v.c, arg1);
            player_dribble_chase_speed_get(&v, i);
            p->x4C = fixed_mul(v.c, arg1);
            player_speed_get(&v, i);
            p->x54 = fixed_mul(v.c, arg1);
            player_ball_speed_get(&v, i);
            p->x5C = fixed_mul(v.c, arg1);
        }
    }
}
