/* players_start_all_tasks - Starts the behaviour job of every player who is on the pitch, then the ball's job. */
typedef unsigned char u8; typedef unsigned short u16;
typedef struct { u16 flags; char pad[0xFE]; } P;
extern P D_800F7D28[];
void D_8002E3B0(void);
void player_task_start(void (*)(void), P *, u8);
void ball_reset_start_task(void);
void players_start_all_tasks(void) {
    u16 i;
    for (i = 0; i < 0x16; i++) {
        if (D_800F7D28[i].flags & 0x8000) {
            player_task_start(D_8002E3B0, &D_800F7D28[i], i);
        }
    }
    ball_reset_start_task();
}
