/* prematch_setup_task - Background job that runs the pre-match team setup screen, then applies the substitutions chosen there for both teams and puts players and ball at their kick-off spots. */
typedef int s32; typedef signed char s8; typedef unsigned char u8;
typedef struct { s32 w[6]; } B24;
extern u8 D_801034E9;
void prematch_setup_task(s32 arg0);
void prematch_team_setup_screen(void);
void lineup_changes_apply(s32, B24 *);
void match_objects_reset(s8);
void task_exit(void);
void prematch_setup_task(s32 arg0) {
    B24 a, b;
    prematch_team_setup_screen();
    lineup_changes_apply(0, &a);
    lineup_changes_apply(1, &b);
    match_objects_reset((s8)arg0);
    D_801034E9 = 0;
    task_exit();
}
