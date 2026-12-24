/* match_resume_tasks - Unfreezes the match after a pause. */
typedef int s32; typedef unsigned char u8;
extern u8 D_800F7852;
void task_resume(s32);
void match_resume_object_tasks(void);
void match_resume_tasks(void) {
    D_800F7852 = 0;
    task_resume(2);
    task_resume(3);
    task_resume(0xC);
    task_resume(0xD);
    task_resume(4);
    match_resume_object_tasks();
}
