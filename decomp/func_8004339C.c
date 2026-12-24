/* ai_close_down_heading - Works out which way a computer defender should run to close down the opponent with the ball: if the carrier is coming straight at him he aims a little to one side to cut him off, otherwise he runs on an intercept course. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[6];
    s16 spin;
    u8 pad8[0xA - 8];
    s16 unkA;
    u8 padC[0x2C - 0xC];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;
extern Obj D_800F7D28[];
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
s32 opponent_in_special_dribble();
s32 angle_diff();
s32 angle_sub_signed();
s32 angle_from_attacked_goal();
s32 intercept_heading_get();
s32 SquareRoot0_v3(s32);
s32 ratan2_v4(s32, s32);

s32 ai_close_down_heading(Obj *arg0, u8 arg1) {
    s32 ret;
    s16 h;
    s16 v;
    s32 d;

    if (opponent_in_special_dribble(arg1) != 0) {
        h = D_800F9560[arg1];
        ret = (s16)angle_diff(h, D_800F7D28[D_800F0EE5].spin);
        if (ret < 0x2AA) {
            d = SquareRoot0_v3(D_800E9780[arg1]) << 12;
            angle_diff(D_800F7D28[D_800F0EE5].unkA, angle_from_attacked_goal(&D_800F7D28[D_800F0EE5], D_800F0EE5));
            ret = (s16)ratan2_v4(0x155554, d);
            if (angle_sub_signed(h, arg0->unkA) < 0) {
                ret = (s16)(h + ret);
            } else {
                ret = (s16)(h - ret);
            }
        } else {
            ret = intercept_heading_get(arg0, D_800F0F42, arg0->speed, arg0->accel, arg0->unk2C, 0x369D0, 0x1E);
        }
    }
    return ret;
}
