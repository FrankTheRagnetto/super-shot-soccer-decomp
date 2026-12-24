/* set_piece_wait_kick - During a corner keeps the teams moving into shape and waits for the kicker to pass, kick or shoot, but gives up if the kicker is changed so the corner can be set up again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800DF5E8[];
extern u8 D_800F77AC;
void team_positions_update(void);
s32 match_event_wait_any(u16, u16, u16);
void task_sleep(s32);

s32 set_piece_wait_kick(u16 arg0, u16 arg1, u16 arg2, s32 arg3) {
    s32 ret;
    u16 val;

    for (;;) {
        team_positions_update();
        ret = match_event_wait_any(arg0, arg1, arg2);
        if (ret != 0) {
            return ret;
        }
        if (arg3 == 0) {
            val = D_800DF5E8[0];
        } else {
            val = D_800DF5E8[1] + 11;
        }
        if (D_800F77AC != val) {
            return 0;
        }
        task_sleep(1);
    }
}
