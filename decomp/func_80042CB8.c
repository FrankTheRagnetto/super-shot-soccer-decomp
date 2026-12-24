/* ai_pass_choose - Decides whether a computer player passes and to whom: tries several directions, starting from the one toward the goal, and picks the team-mate with the fewest opponents in between; opponents close by make him pass more often. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    u8  pad20[0x100 - 0x20];
} Obj;
typedef struct {
    u16 angle;
    u8 b2;
    u8 b3;
} Dir;
extern Obj D_800F7D28[24];
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern u8 D_800FC270[];
extern u8 D_800FC280[];
extern u8 D_800FC290[];
extern u16 D_800D1650[];
extern u16 D_800D1660[];
extern u8 D_800E9658;
s32 ball_in_attacked_box(u16);
u16 ai_count_blockers_toward(void *, u8, s16, u8 *);
u8 percent_scale_u8(u8, u16);
s16 angle_from_attacked_goal(void *, u8);
int attack_heading(u8);
u16 angle_diff(s16, s16);
s16 angle_sub_signed();
s32 most_advanced_teammate_x(u8);
u8 rand_byte(void);

s32 ai_pass_choose(Obj *self, u8 idx, Dir *dir, Dir *out) {
    u8 tmp;
    u16 n;
    u16 cnt;
    u16 i;
    u16 j;
    u16 base;
    u8 lvl;
    s16 ang;
    s32 r;
    s16 a;
    s16 t;
    u16 m;
    s32 side;
    u16 res;
    u8 best;

    n = 0;
    cnt = 0;
    base = 1;
    lvl = dir->b3;
    if (idx < 11) {
        base = 12;
    }
    ang = dir->angle + 0x800;
    for (i = base; i < base + 10; i++) {
        if (!(D_800F7D28[i].flags & 0x2000) && D_800E9780[i] <= 0x718E3) {
            D_800FC270[cnt++] = i;
            if ((s16)angle_diff(ang, D_800F9560[i]) < 0x238) {
                n++;
            }
        }
    }
    if (cnt != 0) {
        if (n != 0) {
            lvl = percent_scale_u8(lvl, 0xC8);
        } else {
            lvl = percent_scale_u8(lvl, 0x78);
        }
    }
    r = ball_in_attacked_box(idx);
    if (r == 1) {
        if (__builtin_abs(self->x - most_advanced_teammate_x(idx)) <= 0x88887) {
            return -1;
        }
    }
    if (rand_byte() >= lvl) {
        goto fail;
    }
    n = 0;
    a = angle_from_attacked_goal(self, idx);
    side = angle_sub_signed(attack_heading(idx), a) <= 0;
    m = 5;
    if (r == 1) {
        m = 8;
    }
    if (cnt != 0) {
        for (i = 0; i < m; i++) {
            if (side == 0) {
                s32 v = a + D_800D1650[i];
                t = v;
            } else {
                s32 v = a - D_800D1650[i];
                t = v;
            }
            for (j = 0; j < cnt; j++) {
                u8 k = D_800FC270[j];
                if (angle_diff(a, D_800F9560[k]) >= 0x5C8) {
                    break;
                }
            }
            if (j == cnt) {
                res = ai_count_blockers_toward(self, idx, t, &tmp);
                if (res < 0x17) {
                    if (tmp == 0) goto found;
                    D_800FC280[n] = res;
                    D_800FC290[n++] = tmp;
                }
            }
        }
    } else {
        for (i = 0; i < m; i++) {
            if (side == 0) {
                s32 v = a + D_800D1660[i];
                t = v;
            } else {
                s32 v = a - D_800D1660[i];
                t = v;
            }
            res = ai_count_blockers_toward(self, idx, t, &tmp);
            if (res < 0x17) {
                if (tmp == 0) goto found;
                D_800FC280[n] = res;
                D_800FC290[n++] = tmp;
            }
        }
    }
    if (n == 0) goto fail;
    best = D_800FC280[0];
    tmp = D_800FC290[0];
    for (i = 1; i < n; i++) {
        if (D_800FC290[i] < tmp) {
            tmp = D_800FC290[i];
            best = D_800FC280[i];
        }
    }
    out->b2 = best;
    out->b3 = (D_800E9658 & 7) + 8;
    return 0;
found:
    out->b2 = res;
    out->b3 = (D_800E9658 & 7) + 4;
    return 0;
fail:
    return -1;
}
