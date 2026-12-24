/* ball_trap_task - The job a player runs to bring a loose ball under control (stop it with a ball-control move), then he goes back to his normal behaviour. */
#include "m2c_macros.h"
typedef unsigned char u8;
typedef struct { char pad[0x18]; int x; } O;
void ball_trap_move_run(void *, u8);
void player_task_restart(u8);
/* own body matches 27/27; target span (39 words) also holds ball_trap_task, written below */
void ball_trap_task(void *o, u8 id) {
    ball_trap_move_run(o, id);
    player_task_restart(id);
}
