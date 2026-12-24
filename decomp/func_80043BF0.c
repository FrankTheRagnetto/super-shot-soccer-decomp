/* ai_press_style_goal_side - Third pressing style of a computer defender: he stays on the straight line between the ball carrier and the goal he defends, giving ground at a set distance, until his waiting time runs out or the carrier gets near, then closes him down. */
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
    u8  pad20[0x30 - 0x20];
    s32 speed;
    s32 accel;
    u8  pad38[0x80 - 0x38];
    s16 unk80;
    u8  pad82[0xC9 - 0x82];
    u8  unkC9;
    u8  padCA[0x100 - 0xCA];
} Obj;

typedef struct P3 {
    u8  pad00[0x13];
    u8  unk13;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} P3;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u32 D_800E9780[];
extern s16 D_800F9560[];

int ai_close_down_heading();
int player_attack_dir();
int angle_from_attacked_goal();
int angle_diff();
int stub_return_zero();
int obj_dist_to_point();
int angle_from_point();
int SquareRoot0_v3();
int rsin();
int rcos_v3();
int fixed_mul();

void ai_press_style_goal_side(Obj *o, u8 p, P3 *t) {
    s32 h;
    s32 lim;
    s32 w;
    s32 gx;
    s32 r;
    s32 xx;
    s32 m;
    s32 a;
    s32 x;
    s32 y;
    s32 d;
    u32 q;
    u16 k;
    u8 c;

    w = t->unk14;
    lim = 0x88888;
    if (player_attack_dir(p) == 0) {
        gx = 0x1C00000;
    } else {
        gx = -0x1C00000;
    }
    x = (t->unk18 - gx) >> 12;
    y = t->unk1C >> 12;
    xx = x * x;
    r = SquareRoot0_v3(xx + y * y) << 12;
    m = obj_dist_to_point(&D_800F7D28[D_800F0F42], gx, 0);
    a = angle_from_attacked_goal(&D_800F7D28[D_800F0EE5], D_800F0EE5);
    if (m <= r) {
        w = r - w;
        if (m < w) {
            w = m;
        }
        x = gx + fixed_mul(rsin(a), w);
        y = fixed_mul(rcos_v3(a), w);
    } else {
        x = t->unk18 = D_800F7D28[23].x;
        y = t->unk1C = D_800F7D28[23].y;
        x -= fixed_mul(rsin(a), w);
        y -= fixed_mul(rcos_v3(a), w);
    }
    xx = ((x - D_800F7D28[23].x) >> 12) * ((x - D_800F7D28[23].x) >> 12);
    d = SquareRoot0_v3(xx + ((y - D_800F7D28[23].y) >> 12) * ((y - D_800F7D28[23].y) >> 12)) << 12;
    if (D_800E9780[p] < 0xA290 && o->accel >= o->speed && D_800F7D28[D_800F0F42].speed == 0) {
        k = D_800F9560[p];
        o->unkC9 = 1;
        o->unk80 = k + 0x800;
    } else if (d < lim || t->unk13 == 0) {
        o->unk80 = ai_close_down_heading(o, p);
        a = angle_diff(angle_from_attacked_goal(&D_800F7D28[D_800F0F42], D_800F0F42), D_800F9560[p]);
        o->unkC9 = 1;
        if ((s16)a < 0x600 && stub_return_zero(p) == 0) {
            o->unkC9 = 2;
        }
    } else {
        d = obj_dist_to_point(o, x, y);
        h = angle_from_point(o, x, y);
        if (o->speed == 0) {
            if (d < 0x88888) {
                c = 0;
            } else if (d < 0x199999) {
                c = 1;
            } else {
                c = 2;
            }
        } else {
            c = 0;
            q = d / o->speed;
            if (D_800F7D28[D_800F0F42].speed < 0xA000) {
                if (q > 8) c = 1;
                if (q > 12) c = 2;
            } else {
                if (q > 4) c = 1;
                if (q > 6) c = 2;
            }
        }
        o->unk80 = h;
        if (stub_return_zero(p) == -1 && c == 2) {
            c = 1;
        }
        o->unkC9 = c;
    }
}
