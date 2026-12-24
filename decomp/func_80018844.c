/* group_opponent_on_matchday - Tells which team a team meets on a given matchday of its Cup group (the fixed 4-team round-robin). */
typedef int s32;
typedef struct { s32 pad; s32 ids[1]; } R;
extern s32 D_800D0838;
extern s32 D_800D083C[][3];
R *group_find_team();
s32 group_opponent_on_matchday(s32 arg0, s32 arg1) {
    R *r = group_find_team();
    s32 i;
    if (r == 0) {
        return -1;
    }
    for (i = 0; i < D_800D0838; i++) {
        if (r->ids[i] == arg0) {
            break;
        }
    }
    return r->ids[D_800D083C[i][arg1]];
}
