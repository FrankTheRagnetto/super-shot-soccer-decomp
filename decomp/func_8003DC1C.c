/* first_time_shot_move_run - Carries out a first-time shot (volley or header): the player meets the ball at the chosen moment and strikes it at goal; a ball arriving from the special pass is hit with the special strike instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    u16 heading;
    s16 spin;
    s16 unk08;
    u16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x64 - 0x38];
    s32 unk64;
    u8  pad68[0x6E - 0x68];
    u16 unk6E;
    u8  unk70;
    u8  pad71[2];
    u8  unk73;
    s16 unk74;
    u8  pad76[0x80 - 0x76];
    u16 unk80;
    u8  pad82[0xBE - 0x82];
    u8  unkBE;
    u8  unkBF;
    u8  shot_power;
    s8  unkC1;
    u8  padC2[0xCC - 0xC2];
    u32 unkCC;
    u8  unkD0;
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

typedef struct {
    u8  unk0;
    u8  pad1;
    u8  unk2;
    u8  pad3;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 pad12;
} ShotEntry;

typedef struct { s32 x, y, z, w; } TrailPoint;

extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern ShotEntry D_800D23B0[];
extern ShotEntry D_800D2540[];
extern ShotEntry D_800D26F8[];
extern ShotEntry D_800D2478[];
extern ShotEntry D_800D2608[];
extern ShotEntry D_800D27E8[];
extern s16 D_800F9560[];
extern TrailPoint D_800F7918[];
extern Obj D_800F7D28[];

int angle_sub_signed();
u8 run_cycle_phase();
int angle_midpoint();
int angle_diff();
int fixed_mul();
int rsin();
int rcos_v3();
int player_anim_start_turned();
void task_sleep();
int obj_jump_to_point_in_frames();
int move_to_point_in_frames();
int special_shot_bowls_player();
int player_strike_loose_ball_at_goal();
int player_attack_dir();
int player_shoot();
u16 shot_direction_get();
int ball_deflect_off_player();
int player_anim_start_add_turn();
int player_task_restart();

void first_time_shot_move_run(Obj *obj, u8 id) {
    VECTOR off;
    VECTOR pos;
    ShotEntry *e;
    s8 n;
    u8 idx;
    u16 angle;
    u8 kk;
    s16 side;
    u32 flip;
    u16 anim;
    s16 rot;
    s32 dist;
    s16 dir;
    s16 a;
    s16 b;
    s32 i;
    s32 dx, dy, dz;
    s32 flag;
    u8 k;
    s8 c;
    s32 sum;
    u16 h;
    u16 spd;
    s32 v;
    u8 t;

    if (D_800F0EE5 == id) {
        D_800F0EE5 = 0x17;
    }
    n = obj->unkC1;
    idx = obj->shot_power & 0xF;
    angle = shot_direction_get(obj, id, 0);
    flip = (u32)angle_sub_signed(D_800F9560[id], angle) >> 31;
    if (idx == 0) {
        if (!(obj->shot_power & 0xE)) {
            flip = 0;
        }
        if ((u32)(obj->unk6E - 0x24) < 0x4C) {
            idx = 10;
            t = run_cycle_phase(obj);
            if (flip == 1) {
                if (t >= 12) {
                    t = t - 12;
                } else {
                    t = t + 12;
                }
            }
            if ((u8)(t - 6) < 11) {
                idx = 11;
            }
        }
    }
    switch (obj->shot_power >> 4) {
    case 0:
        e = &D_800D23B0[idx];
        break;
    case 1:
        e = &D_800D2540[idx];
        break;
    case 2:
        e = &D_800D26F8[idx];
        break;
    case 3:
        e = &D_800D2478[idx];
        break;
    case 4:
        e = &D_800D2608[idx];
        break;
    case 5:
        e = &D_800D27E8[idx];
        break;
    }
    anim = e->unkE;
    rot = e->unkC;
    dist = e->unk8;
    if (flip == 1) {
        rot = -rot;
        anim ^= 1;
        dir = (e->unk10 + angle) & 0xFFF;
    } else {
        dir = (angle - e->unk10) & 0xFFF;
    }
    if ((anim & 0xFFFE) == 0xF2) {
        dir = (s16)obj->unk0A;
    }
    a = angle_midpoint(dir, (s16)obj->unk0A);
    b = (s16)angle_diff(a, (s16)obj->unk0A) / n;
    sum = a + rot;
    off.vx = fixed_mul(rsin(sum), dist);
    off.vy = fixed_mul(rcos_v3(sum), dist);
    i = n - 1;
    off.vz = fixed_mul(e->unk4, obj->unk64);
    pos.vx = D_800F7918[i].x + off.vx;
    pos.vy = D_800F7918[i].y + off.vy;
    pos.vz = D_800F7918[i].z - off.vz;
    if (pos.vz < 0) {
        pos.vz = 0;
    }
    spd = ((e->unk0 << 8) + 0x80) / n;
    obj->vz = 0;
    obj->gravity = 0x1000;
    obj->accel = -(obj->speed / 4);
    obj->spin = dir;
    player_anim_start_turned(obj, id, anim, spd, b, 0);
    if (e->unk2 != 0) {
        while (e->unk2 > obj->unk73) {
            task_sleep(1);
            if (n >= 2) {
                n--;
            }
        }
        if (n < 2) {
            n = 2;
        }
        obj_jump_to_point_in_frames(obj, &pos, (u8)n);
    } else {
        task_sleep(1);
        n = i;
        if (n < 2) {
            n = 2;
        }
        move_to_point_in_frames(obj, &pos, (u8)n);
    }
    flag = 0;
    task_sleep(n);
    dz = D_800F7D28[23].z - off.vz - obj->z;
    dx = (D_800F7D28[23].x + off.vx - obj->x) >> 12;
    dy = (D_800F7D28[23].y + off.vy - obj->y) >> 12;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx * dx + dy * dy < 0x1210 && dz < 0x6D3A0 && D_800F7D28[23].unkCC >= 2) {
        kk = D_800F7D28[23].kick;
        if (obj->unk02 == 0x1C && kk == 0x12) {
            side = -0x2AA;
            if (obj->y < 0) {
                side = 0x2AA;
            }
            if (player_attack_dir(id)) {
                side = -side;
            }
            player_shoot(obj, id, side, 0x12);
            flag = 1;
        } else {
            if (special_shot_bowls_player(id) == -1) {
                return;
            }
            idx = obj->shot_power & 7;
            if (idx >= 5) {
                idx -= 5;
            }
            if (obj->shot_power >= 0x30) {
                idx += 5;
            }
            player_strike_loose_ball_at_goal(obj, id, idx);
            flag = 1;
        }
    }
    obj->unk74 = 0x100;
    obj->speed = fixed_mul(obj->speed, 0xC00);
    obj->accel = -(obj->speed / 16);
    if ((anim & 0xFFFE) == 0xF2) {
        obj->heading = obj->unk0A;
    }
    task_sleep(1);
    obj->unkC1 = 0;
    n = -1;
    while (!(obj->unk70 & 0x80)) {
        if (--n == 0) {
            obj->speed = fixed_mul(obj->speed, 0xC00);
            obj->accel = -(obj->speed / 16);
        }
        if (!flag && D_800F0F42 == 0x17 && obj->unkBE != 0) {
            ball_deflect_off_player(obj, id, angle, 1);
            flag = 1;
        }
        task_sleep(1);
    }
    obj->speed = 0;
    obj->accel = 0;
    player_anim_start_add_turn(obj, id, 0, 0x100, 0xE3, 0);
    player_task_restart(id);
}
