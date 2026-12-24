/* player_kick_charged - If the player has the ball he kicks it with the power charged by holding (or, at a throw-in, mashing) the button, in one of five styles. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 pad02[0xC0 - 2]; u8 shot_power; u8 padC1[0x100 - 0xC1];
} Obj;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern u8 D_800E9624;
void ball_touch_record(Obj *, u8, s32, s32);
void match_event_push(s32, u8, s32);
void ball_kick_long_or_throw(Obj *, u8, s16, u8, s32);
void ball_shoot_power_curve_a(u8, s16, u8);
void ball_kick_long_plain(u8, s16, u8);
void ball_kick_curl_soft(u8, s16, u8);

void player_kick_charged(Obj *obj, u8 id, s16 arg2, u16 kind)
{
    if (D_800F0F42 == id) {
        D_800F7C71 = id;
        ball_touch_record(obj, id, 1, 0);
        D_800F0EE5 = D_800F0F42 = 0x17;
        D_800E9624 = 4;
        match_event_push(3, id, 0);
        switch (kind) {
        case 0:
            ball_kick_long_or_throw(obj, id, arg2, obj->shot_power, 1);
            break;
        case 1:
            ball_shoot_power_curve_a(id, arg2, obj->shot_power);
            break;
        case 2:
            ball_kick_long_plain(id, arg2, obj->shot_power);
            break;
        case 3:
            ball_kick_long_or_throw(obj, id, arg2, obj->shot_power, 0);
            break;
        case 4:
            ball_kick_curl_soft(id, arg2, obj->shot_power);
            break;
        }
    }
}
