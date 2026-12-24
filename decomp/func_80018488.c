/* group_set_result_teams - Records a result between two teams, finding their group and places first. */
typedef int s32;
typedef struct { s32 x0; s32 ids[1]; } T;
extern s32 D_800D0838;
T *group_find_team(s32); void group_set_result(T *, s32, s32, s32);
s32 group_set_result_teams(s32 arg0, s32 arg1, s32 arg2) {
    T *t;
    s32 a, b, i;
    t = group_find_team(arg0);
    b = -1;
    if (t == 0) {
        return -2;
    }
    a = -1;
    for (i = 0; i < D_800D0838; i++) {
        if (t->ids[i] == arg0) a = i;
        if (t->ids[i] == arg1) b = i;
    }
    if (b < 0 || a < 0) {
        return -3;
    }
    group_set_result(t, a, b, arg2);
    return 0;
}
