/* ai_throwin_target_choose - Chooses where a computer player throws the ball at a throw-in: half of the time to the team-mate found in front of him, otherwise toward a team-mate standing at medium distance on the goal side, or in a partly random direction. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8  pad04[0x18 - 0x04];
    s32 x; s32 y;
    u8  pad20[0x80 - 0x20];
    s16 unk80;
    u8  pad82[0x100 - 0x82];
} Obj;
extern Obj D_800F7D28[24];
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
s16 angle_from_point(void *, s32, s32);
s16 angle_from_attacked_goal(void *, u8);
u16 angle_diff(s16, s16);
s8 player_side_of_x(u16 *, u8, s32);
int pass_target_find();
u8 rand_byte(void);
unsigned short rand16(void);
u8 rand_below(u8);

s16 ai_throwin_target_choose(Obj *arg0, u8 arg1, u16 *arg2, s16 arg3) {
    u8 list[8];
    s32 r;
    u16 i;
    s32 base;
    s16 first;
    s16 v;
    u8 cnt;
    s16 ang;
    s16 d;
    s32 t;
    s16 a;

    if (rand_byte() < 0x7F) {
        r = pass_target_find(arg0, arg1, arg0->unk80);
        if (r != 0x1F) {
            *arg2 = r;
            return arg3;
        }
    }
    *arg2 = 0x1F;
    if (arg1 < 11) {
        base = 1;
    } else {
        base = 12;
    }
    ang = angle_from_attacked_goal(arg0, arg1) + 0x800;
    cnt = 0;
    first = base;
    for (i = first; i < base + 10; i++) {
        if (arg1 == i) {
            continue;
        }
        if (D_800F7D28[i].flags & 0x2000) {
            continue;
        }
        if (D_800E9780[i] <= 0x1C6E39) {
            continue;
        }
        if (D_800E9780[i] > 0xB1BE38) {
            continue;
        }
        v = angle_diff(ang, D_800F9560[i]);
        if (v < 0x238) {
            list[cnt++] = i;
            if (cnt >= 4) {
                break;
            }
        }
    }
    if (cnt != 0) {
        v = list[rand_below(cnt)];
        return D_800F9560[v] + 0x800;
    }
    if (arg0->x > 0x1155559) {
        if (player_side_of_x((u16 *)arg0, arg1, 0) == 1) {
            t = 0x1592C5A;
        } else {
            t = -0x12147A9;
        }
        v = angle_from_point(arg0, t, 0);
        return v + ((rand16() & 0xFF) - 0x80);
    } else if (arg0->x < -0x1155559) {
        if (player_side_of_x((u16 *)arg0, arg1, 0) == 1) {
            t = -0x1592C5A;
        } else {
            t = 0x12147A9;
        }
        v = angle_from_point(arg0, t, 0);
        return v + ((rand16() & 0xFF) - 0x80);
    }
    v = (rand16() & 0x1FF) - 0x100;
    return arg3 + v;
}
