/* keeper_rush_out - The goalkeeper throws himself out at the ball at an opponent's feet and grabs it if his hands reach it, then gets up holding it or empty-handed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    u8  pad24[0x2C - 0x24];
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x70 - 0x38];
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    u8  pad74[0xBE - 0x74];
    u8  unkBE;
    u8  padBF[0x100 - 0xBF];
} Obj;

typedef struct { s32 x, y, z, w; } TrailPoint;

typedef struct {
    u8 b0, b1, b2, b3;
    s32 unk4;
    s32 dist;
    s16 ang;
    u16 side;
    s32 unk10;
} Zone;

extern TrailPoint D_800F7918[];
extern Zone D_800D2D64[];
extern u8 D_800F0F42;

void task_sleep();
void player_anim_start_turned();
void player_anim_start_add_turn();
void player_anim_start();
s32 ball_near_hand(u8, u32);
void ball_hand_holder_set(u8, u8);
void ball_hand_holder_clear_if(u8);
void special_shot_finish(u8);
u8 special_shot_family_get(u8);
s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
u16 angle_diff(s16, s16);
s16 angle_sub_signed(s16, s16);
void obj_brake_to_anim_end();
int fixed_mul();
s32 keeper_box_margin(Obj *, u8);
s32 keeper_try_catch(void *, u8);
int rsin();
int rcos_v3();
int SquareRoot0_v3();

void keeper_rush_out(Obj *o, u8 arg1) {
    TrailPoint pos;
    u8 i;
    u8 cnt;
    u8 lim;
    u8 done;
    u16 side;
    u16 t;
    s16 ang;
    s16 a;
    s32 dist;
    s32 max;
    s32 v;
    s32 k;

    o->flags |= 0x800;
    side = D_800D2D64[17].side;
    ang = D_800D2D64[17].ang;
    dist = D_800D2D64[17].dist;
    i = 8;
    a = angle_from_point(o, D_800F7918[i].x, D_800F7918[i].y);
    if (angle_sub_signed(o->spin, a) > 0) {
        side ^= 1;
        ang = -ang;
    }
    t = (D_800D2D64[17].b0 << 8) / (i + 1);
    o->spin = a;
    a = angle_diff(a, o->unk0A);
    player_anim_start_turned(o, arg1, side, t, a / (i >> 1), 0);
    ball_hand_holder_set(arg1, (side & 1) == 0 ? 1 : 3);
    if (special_shot_family_get(arg1) == 0x1E) {
        lim = 0;
        max = 0x64000;
    } else {
        lim = 3;
        max = 0x3C000;
    }
    done = 0;
    cnt = 0xD;
    o->flags |= 0x4000;
    while (!(o->unk70 & 0x80)) {
        if (cnt != 0) {
            if (done == 0 && lim < i && D_800F0F42 != 0x17) {
                a = o->spin + ang;
                pos.x = D_800F7918[i].x + fixed_mul(rsin(a), dist);
                pos.y = D_800F7918[i].y + fixed_mul(rcos_v3(a), dist);
                o->heading = angle_from_point(o, pos.x, pos.y);
                v = (SquareRoot0_v3(obj_dist2_to_point(o, pos.x, pos.y)) << 12) / (i + 1);
                if (v > max) {
                    v = max;
                }
                i--;
                o->unk2C = o->speed = v;
                o->accel = 0;
            }
            cnt--;
            if (cnt == 0) {
                obj_brake_to_anim_end(o, arg1);
            }
        }
        if (done == 0 && (o->unkBE == 1 || ball_near_hand(arg1, 0x1210) == 1)) {
            done = 1;
            if (keeper_try_catch(o, arg1) == -1) {
                return;
            }
            if (keeper_box_margin(o, arg1) <= 0x333331) {
                o->speed = o->accel = 0;
            }
        }
        task_sleep(1);
    }
    if (special_shot_family_get(arg1) == 0x1E) {
        special_shot_finish(arg1);
    }
    o->speed = o->accel = 0;
    o->flags &= 0xB7FF;
    a = 0x400;
    if (o->x < 0) {
        a = -0x400;
    }
    o->accel = 0x547;
    o->speed = 0x3000;
    o->heading = o->spin = a;
    o->unk2C = 0x6000;
    k = 0x1E;
    if (done == 1) {
        k = 0x1F6;
    }
    player_anim_start(o, arg1, k, 0x100, 0xE3, side & 1);
    a = 0;
    while (!(o->unk70 & 0x80)) {
        if (a == 0 && o->unk73 >= 0x14) {
            o->accel = -0x800;
            a = 1;
        }
        if (done == 0 && o->unk73 < 8 && (o->unkBE == 1 || ball_near_hand(arg1, 0x1210) == 1)) {
            done = 1;
            if (keeper_try_catch(o, arg1) == -1) {
                return;
            }
        }
        task_sleep(1);
    }
    o->speed = o->accel = o->unk2C = 0;
    if (D_800F0F42 == arg1) {
        player_anim_start_add_turn(o, arg1, 0x10, 0x100, 0xE3, side & 1);
        while (o->unk02 == o->action) {
            task_sleep(1);
        }
    } else {
        ball_hand_holder_clear_if(arg1);
    }
}
