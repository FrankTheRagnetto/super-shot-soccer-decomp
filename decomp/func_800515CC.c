/* special_fx_followup_task - Background task that plays the after-effect of a team's special shot when it finishes, if that shot has one. */
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 D_800D9508[][2];
extern void (*D_800D3A40[])(int, int, u8, u8);
void fx_wait_one_frame(void);
void special_fx_task_end(void);
void special_shot_sfx_stop_team(int);
int special_sound_script_get(u8);
void special_followup_fx_get(u8 *, u16, u8);
void special_fx_followup_task(u8 arg0, u16 arg1, u16 arg2) {
    u8 buf[2];
    int h;
    fx_wait_one_frame();
    if (arg0 >= 11) {
        special_shot_sfx_stop_team(2);
    } else {
        special_shot_sfx_stop_team(1);
    }
    if (arg2 != 0) {
        h = special_sound_script_get(D_800D9508[arg1][1]);
    } else {
        h = special_sound_script_get(D_800D9508[arg1][0]);
    }
    if (arg1 != 0x6A) {
        special_followup_fx_get(buf, arg1, arg2);
        if (buf[0] != 0x22) {
            D_800D3A40[buf[0]](h, 0, arg0, buf[1]);
        }
    }
    special_fx_task_end();
}
