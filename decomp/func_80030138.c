/* controlled_move_with_ball - While the player in control has the ball, picks every moment the right dribbling move (stand, dribble, dash, turn) from the pad direction, the dash button and his current speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef void (*Handler)(u8 *, u8, u8);
extern u8 D_800F0F42;
extern Handler D_800D1524[];
extern Handler D_800D1534[];
extern Handler D_800D1574[];
u8 player_run_speed_level();
int angle_gap_band();

void controlled_move_with_ball(u8 *arg0, u8 arg1) {
    u8 cnt;
    s32 last;
    s32 idx;
    u8 r;

    last = 0x63;
    while (arg0[3] == 8 && D_800F0F42 == arg1) {
        cnt++;
        switch (arg0[0xC9]) {
        case 0:
            r = player_run_speed_level(arg0);
            if (r != last) {
                last = r;
                cnt = 0;
            }
            D_800D1524[r](arg0, arg1, cnt);
            break;
        case 1:
            r = player_run_speed_level(arg0);
            idx = angle_gap_band(arg0, *(s16 *)(arg0 + 0x80), *(s16 *)(arg0 + 6)) | (r << 2);
            {
                s32 t = (u8)idx;
                t += 0x10;
                if (t != last) {
                    last = (u8)t;
                    cnt = 0;
                }
            }
            D_800D1534[idx](arg0, arg1, cnt);
            break;
        case 2:
            r = player_run_speed_level(arg0);
            idx = angle_gap_band(arg0, *(s16 *)(arg0 + 0x80), *(s16 *)(arg0 + 6)) | (r << 2);
            {
                s32 t = (u8)idx;
                t += 0x20;
                if (t != last) {
                    last = (u8)t;
                    cnt = 0;
                }
            }
            D_800D1574[idx](arg0, arg1, cnt);
            break;
        }
    }
}
