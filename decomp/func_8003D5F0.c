/* first_time_kick_move_run - Carries out a first-time kick: the player moves or jumps to meet the ball at the chosen moment with the chosen move and knocks it on in the chosen direction, with nobody owning it afterwards. */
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
    u8  padD0[0x100 - 0xD0];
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
extern ShotEntry D_800D2158[];
extern ShotEntry D_800D2220[];
extern ShotEntry D_800D22E8[];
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
int player_hit_loose_ball();
int ball_deflect_off_player();
int player_anim_start_add_turn();
int player_task_restart();

void first_time_kick_move_run(Obj *obj, u8 id) {
    VECTOR off;
    VECTOR pos;
    ShotEntry *e;
    s8 n;
    u8 idx;
    u16 angle;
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
    angle = obj->unk80 & 0xFFF;
    flip = (u32)angle_sub_signed((s16)obj->unk0A, angle) >> 31;
    if (idx == 0) {
        if (!(obj->shot_power & 0xF0)) {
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
        e = &D_800D2158[idx];
        break;
    case 1:
        e = &D_800D2220[idx];
        break;
    case 2:
        e = &D_800D22E8[idx];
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
    h = obj->unk0A;
    if ((anim & 0xFFFE) == 0xF2) {
        dir = (s16)h;
    }
    a = angle_midpoint(dir, (s16)h);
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
        if (special_shot_bowls_player(id) == -1) {
            return;
        }
        idx = obj->shot_power & 7;
        if (idx >= 5) {
            idx -= 5;
        }
        player_hit_loose_ball(obj, id, angle, idx);
        flag = 1;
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
