/* ai_shot_choose - Decides whether a computer player with the ball shoots now, and if so to which side of the goal (looking at where the goalkeeper stands or if he is down) and how strongly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x100 - 0x02];
} Obj;
typedef struct B4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} B4;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];
extern u32 D_800EC598[][22];
extern u32 D_800E9658;
int player_beat_keeper_chance_get(); u32 rand_byte(); int angle_from_attacked_goal(); int angle_diff(); int angle_sub_signed();
u32 dist2_to_attacked_goal(); void ai_aim_like_pad(); int player_attack_dir(); int angle_from_point(); int rand_below();
u32 percent_scale_u8(); int ai_shot_power_by_goal_distance(); int opponents_block_direction();

s32 ai_shot_choose(s32 arg0, u8 arg1, B4 *arg2, B4 *arg3) {
    u32 r;
    u32 now;
    s32 k;
    s16 h;
    Obj *p;
    Obj *base;
    s32 d;
    s32 x;
    s32 y;
    s32 z;
    s32 o;
    u32 r2;
    s16 t;
    u8 lt;

    r = player_beat_keeper_chance_get(arg1);
    if (rand_byte() < r) {
        d = angle_from_attacked_goal(arg0, arg1);
        now = rand_byte();
        lt = arg1 < 0xB;
        k = 0;
        if (lt) {
            k = 0xB;
        }
        h = D_800F9560[k] + 0x800;
        base = D_800F7D28;
        p = (Obj *)((k << 8) + (u32)base);
        if (p->flags & 0x2000) {
            if (now < percent_scale_u8(arg2->unk2, 0xC8)) {
                ai_aim_like_pad(arg0, arg1, 2);
                arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
                return 0;
            }
        } else {
            t = angle_diff(d, h);
            if (t >= 0xE4) {
                if (now < percent_scale_u8(arg2->unk2, 0xC8)) {
                    if (angle_sub_signed(d, h) > 0) {
                        ai_aim_like_pad(arg0, arg1, 4);
                    } else {
                        ai_aim_like_pad(arg0, arg1, 0);
                    }
                    arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
                    return 0;
                }
            } else {
                r2 = dist2_to_attacked_goal(arg0, arg1);
                o = 0xB;
                if (lt) {
                    o = 0;
                }
                if (r2 < dist2_to_attacked_goal(p, o)) {
                    ai_aim_like_pad(arg0, arg1, 2);
                    arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
                    return 0;
                }
                if (D_800EC598[arg1][k] <= 0xFF800) {
                    if (now < percent_scale_u8(arg2->unk2, 0xC8)) {
                        if (!(D_800E9658 & 1)) {
                            ai_aim_like_pad(arg0, arg1, 0);
                        } else {
                            ai_aim_like_pad(arg0, arg1, 4);
                        }
                        arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
                        return 0;
                    }
                }
            }
        }
        if (opponents_block_direction(arg1, d, 0x155, 0x48C84) == 0) {
            percent_scale_u8(arg2->unk2, 0x46);
        }
        if (rand_byte() < arg2->unk2) {
            x = (player_attack_dir(arg1) == 0) ? -0x1C00000 : 0x1C00000;
            y = angle_from_point(arg0, x, -0x21E098);
            z = angle_from_point(arg0, x, 0x21E098);
            t = angle_diff(h, y);
            if (angle_diff(h, z) < t) {
                ai_aim_like_pad(arg0, arg1, 0);
            } else {
                ai_aim_like_pad(arg0, arg1, 4);
            }
            arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
            return 0;
        }
    }
    if (rand_byte() < arg2->unk2) {
        ai_aim_like_pad(arg0, arg1, (u8)rand_below(5));
        arg3->unk3 = ai_shot_power_by_goal_distance(arg0, arg1);
        return 0;
    }
    return -1;
}
