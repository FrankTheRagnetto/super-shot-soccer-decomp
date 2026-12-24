/* prematch_setup_start - While the match is loading, starts as background job 7 the pre-match team setup (formation, style, substitutions for both players) and then puts everyone on the pitch. */
typedef int s32; typedef signed char s8; typedef unsigned char u8;
typedef struct { s32 w[6]; } B24;
extern u8 D_801034E9;
void prematch_setup_task(s32 arg0);
void task_start_arg1(void (*)(s32), s32, s32);
void prematch_setup_start(s32 arg0) {
    D_801034E9 = 1;
    task_start_arg1(prematch_setup_task, 7, arg0);
}
