/* player_stand_face_ball - When the player in control without the ball is not being moved, he stands still turning to face the ball, in a ready stance if an opponent with the ball is close. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern s16 D_800F9560[];
extern int carrier_chase_side(void *obj, u8 idx);
extern int angle_diff(s32 a, s32 b);
extern void obj_anim_change(void *obj, u8 idx, s32 a, s32 b, s32 c, s32 d);
extern void player_wait_follow_facing(void *obj, s32 n);

void player_stand_face_ball(u8 *obj, u8 idx)
{
    s16 *h;
    s16 *t = D_800F9560;
    s16 d;
    s32 v;

    h = &t[idx];
    *(s32 *)(obj + 0x34) = 0;
    *(s32 *)(obj + 0x30) = 0;
    *(s16 *)(obj + 6) = *h;
    if (carrier_chase_side(obj, idx) != 0) {
        d = angle_diff(*(s16 *)(obj + 6), *h);
        *(s16 *)(obj + 6) = *h;
        if (d < 0x100 || (*(u16 *)(obj + 0x6E) & 0xFFFE) != 4) {
            v = (s16)angle_diff(*(s16 *)(obj + 0xA), *h);
            v /= 8;
            obj_anim_change(obj, idx, 4, 0x100, v, 0);
        } else {
            obj_anim_change(obj, idx, 0, 0x100, 0xE3, 0);
        }
    } else {
        *(s16 *)(obj + 6) = *h;
        v = (s16)angle_diff(*(s16 *)(obj + 0xA), *h);
        v /= 8;
        obj_anim_change(obj, idx, 0, 0x100, v, 0);
    }
    player_wait_follow_facing(obj, 8);
}
