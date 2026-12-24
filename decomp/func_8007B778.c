/* kick_target_in_box_pick - When a long kick or knock-on is played without a direction, chooses where it goes: a team-mate standing in front of the opposing goal (the nearest for a weak kick, the farthest for a strong one), else the goal mouth, with a little random spread. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y; } Vec2;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8  pad04[0x18 - 0x04];
    s32 x; s32 y;
    u8  pad20[0xC0 - 0x20];
    u8  shot_power;
    u8  padC1[0x100 - 0xC1];
} Obj;
extern Obj D_800F7D28[24];
u8 player_attack_dir(short);
s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
void point_at_angle_from_obj(u16 *, s16, s32, u16 **);
s32 dist2_between_objects(void *, u8);
u8 players_in_box_list(u8, u8, s32, s32, s32, s32);
u8 players_in_box_get(s32);
u8 rand_byte(void);

Vec2 kick_target_in_box_pick(Obj *arg1, u8 arg2) {
    Vec2 pt;
    s32 gx;
    u8 n;
    u8 best;
    u8 p;
    s32 i;
    u32 d;
    u32 bd;
    s32 dx;
    s32 dy;

    if (player_attack_dir(arg2) == 0) {
        gx = -0x170A3D4;
    } else {
        gx = 0x170A3D4;
    }
    n = players_in_box_list(arg2 < 11 ? 1 : 12, arg2, gx, 0, 0x4F5C2B, 0xB83C10);
    if (n != 0) {
        if (n == 1) {
            p = players_in_box_get(0);
            pt.x = D_800F7D28[p].x;
            pt.y = D_800F7D28[p].y;
            goto done;
        }
        best = 0x1F;
        if (arg1->shot_power < 10) {
            bd = -1;
            for (i = 0; i < n; i++) {
                p = players_in_box_get((u8)i);
                d = dist2_between_objects(arg1, p);
                if (d > 0xA3C29 && d < bd) {
                    bd = d;
                    best = p;
                }
            }
        } else {
            bd = 0;
            for (i = 0; i < n; i++) {
                p = players_in_box_get((u8)i);
                d = dist2_between_objects(arg1, p);
                if (bd < d) {
                    bd = d;
                    best = p;
                }
            }
        }
        if (best != 0x1F) {
            pt.x = D_800F7D28[best].x;
            pt.y = D_800F7D28[best].y;
            goto done;
        }
    }
    pt.x = gx;
    pt.y = 0;
done:
    if ((u32)obj_dist2_to_point(arg1, pt.x, pt.y) <= 0x523320) {
        point_at_angle_from_obj((u16 *)arg1, angle_from_point(arg1, pt.x, pt.y), 0x91110E, (u16 **)&pt);
    }
    dx = rand_byte() * 0x3333 - 0x111110;
    dy = rand_byte() * 0x3333 - 0x111110;
    pt.x += dx;
    pt.y += dy;
    return pt;
}
