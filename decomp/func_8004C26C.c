/* player_shoot - The player shoots at goal in one of seven ways, including special shots 6 (bouncing) and 0x1D (dead straight); way 0x12 is the strike of a ball in the air and works even if nobody owns it. (name and description are a best reading, not yet confirmed) */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9624;
extern void ball_touch_record(s32, u8, s32, s32);
extern void match_event_push(s32, u8, s32);
extern void ball_shot_to_goal_centre(u8, s32);
extern void special_shot_f01_lob(u8);
extern void special_shot_curve(u8, s16);
extern void special_shot_f07_drive(u8, s16);
extern void special_shot_f1D_straight(u8);
extern void special_shot_f06_bounce(u8);
extern void crowd_react_strike(void);

void player_shoot(s32 arg0, u8 player, s16 arg2, u16 kind)
{
    if (D_800F0F42 == player || kind == 0x12) {
        D_800F7C71 = player;
        ball_touch_record(arg0, player, 2, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        match_event_push(4, player, 0);
        switch (kind) {
        case 0:
            ball_shot_to_goal_centre(player, 0);
            break;
        case 1:
            special_shot_f01_lob(player);
            break;
        case 2:
            special_shot_curve(player, arg2);
            break;
        case 7:
            special_shot_f07_drive(player, arg2);
            break;
        case 0x1D:
            special_shot_f1D_straight(player);
            break;
        case 6:
            special_shot_f06_bounce(player);
            break;
        case 0x12:
            special_shot_curve(player, arg2);
            break;
        }
        crowd_react_strike();
    }
}
