/* goal_net_replay_set - During a replay, shapes the goal net for the frame being shown: bent where the ball is if the ball was in the net, otherwise back at rest. */
typedef int s32;
typedef struct { char p0[0x1718]; s32 x1718; s32 x171C; s32 x1720; } S;
extern S D_800F7D28;
void goal_net_reset(void); void goal_net_bend(s32, s32, s32);
void goal_net_replay_set(s32 arg0) {
    if (arg0 == 0) {
        goal_net_reset();
    } else if (D_800F7D28.x1718 < 0) {
        goal_net_bend(D_800F7D28.x1718 - 0x369D0, D_800F7D28.x171C, D_800F7D28.x1720 + 0xF);
    } else {
        goal_net_bend(D_800F7D28.x1718 + 0x369D0, D_800F7D28.x171C, D_800F7D28.x1720 + 0xF);
    }
}
