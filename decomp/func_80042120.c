/* ai_first_time_shot_aim - Aims a computer player's first-time shot at goal: usually to the side the goalkeeper leaves open, or straight if the goalkeeper is down or beaten, otherwise in a random direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x100 - 0x02];
} Obj;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];
extern u32 D_800EC598[][22];
extern u32 D_800E9658;
int player_beat_keeper_chance_get(); u32 rand_byte(); int angle_from_attacked_goal(); int angle_diff(); int angle_sub_signed();
u32 dist2_to_attacked_goal(); void ai_aim_like_pad(); int player_attack_dir(); int angle_from_point(); int rand_below();

void ai_first_time_shot_aim(s32 arg0, u8 arg1, s32 arg2) {
    u32 r;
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
    if (rand_byte() < r || arg2 == 1) {
        d = angle_from_attacked_goal(arg0, arg1);
        rand_byte();
        lt = arg1 < 0xB;
        k = 0;
        if (lt) {
            k = 0xB;
        }
        h = D_800F9560[k] + 0x800;
        base = D_800F7D28;
        p = (Obj *)((k << 8) + (u32)base);
        if (p->flags & 0x2000) {
            ai_aim_like_pad(arg0, arg1, 2);
            return;
        }
        t = angle_diff(d, h);
        if (t >= 0xE4) {
            if (angle_sub_signed(d, h) > 0) {
                ai_aim_like_pad(arg0, arg1, 4);
                return;
            }
            ai_aim_like_pad(arg0, arg1, 0);
            return;
        }
        r2 = dist2_to_attacked_goal(arg0, arg1);
        o = 0xB;
        if (lt) {
            o = 0;
        }
        if (r2 < dist2_to_attacked_goal(p, o)) {
            ai_aim_like_pad(arg0, arg1, 2);
            return;
        }
        if (D_800EC598[arg1][k] <= 0xFF800) {
            if (!(D_800E9658 & 1)) {
                ai_aim_like_pad(arg0, arg1, 0);
                return;
            }
            ai_aim_like_pad(arg0, arg1, 4);
            return;
        }
        x = (player_attack_dir(arg1) == 0) ? -0x1C00000 : 0x1C00000;
        y = angle_from_point(arg0, x, -0x21E098);
        z = angle_from_point(arg0, x, 0x21E098);
        t = angle_diff(h, y);
        if (angle_diff(h, z) < t) {
            ai_aim_like_pad(arg0, arg1, 0);
            return;
        }
        ai_aim_like_pad(arg0, arg1, 4);
        return;
    }
    ai_aim_like_pad(arg0, arg1, (u8)rand_below(5));
}
