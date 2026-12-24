/* special_shot_available - Tells whether a player can use one of his team's seven special shots or moves right now: the move belongs to him (or to the whole team), the situation of play suits it and the team's special bar holds enough to pay for it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; u8 pad08[0x10]; s32 x; s32 y; u8 pad20[0xE0]; } Obj;
typedef struct { s32 x, y, z; } Pos;
extern Obj D_800F7D28[24];
extern u16 D_800E971C, D_800E971E, D_800F9594, D_800FB536;
extern u8 D_800DBEEC[][7][2];
extern u8 D_800F0F42;
extern s8 D_800FB585;
extern u32 D_800E9780[];
extern s32 D_800F9440;
extern s32 D_800FC380[];
extern Pos D_800FC398[];
extern s32 D_800FC368[];
extern u8 D_800D1680[];
s32 task_is_active(s32);
s32 player_team_has_restart(u32);
u8 player_record_index_get(u8);
u8 player_attack_dir(short);
void ball_forecast_get(u16, void *);
s32 ball_in_own_penalty_area(u8, s32);
int angle_from_point();
int angle_from_attacked_goal();
int angle_diff();
void point_behind_obj();
int obj_in_attacking_half(void *, u8);
s32 nearest_teammate_ahead_find(u8);
s32 ball_low_meeting_frame();

s32 special_shot_available(u8 id, s32 slot, s32 keep) {
    Pos pos;
    s32 ret;
    s32 team;
    s32 side;
    s32 task;
    s32 st;
    s32 n;
    s32 h;
    s32 k;
    u8 shot;
    u8 owner;
    u8 type;
    u8 rec;
    Obj *o;

    ret = 0x6A;
    if (id < 11) {
        team = D_800E971C;
        side = 0;
        task = 10;
    } else {
        team = D_800E971E;
        side = 1;
        task = 11;
    }
    if (D_800F9594 != task) {
        if (task_is_active(task) == 1) {
            return 0x6A;
        }
    }
    st = player_team_has_restart(id);
    shot = D_800DBEEC[team][slot][0];
    if (shot == 0x6A) {
        return 0x6A;
    }
    owner = D_800DBEEC[team][slot][1];
    type = shot / 3;
    if (owner != 0x16) {
        if (type != 30 && type != 31) {
            rec = player_record_index_get(id);
        } else if (id < 11) {
            rec = player_record_index_get(0);
        } else {
            rec = player_record_index_get(11);
        }
        if (rec != owner) {
            return 0x6A;
        }
    }
    if (D_800FB536 == 9) {
        switch (type) {
        case 0: case 1: case 2: case 4: case 6: case 9: case 10: case 11:
        case 12: case 13: case 15: case 16: case 17: case 18:
            if (st == 0 && D_800F0F42 < 0x17) {
                ret = shot;
            }
            break;
        case 19:
            if (st == 0 && D_800F0F42 < 0x17 && nearest_teammate_ahead_find(id) != 0x1F) {
                ret = shot;
            }
            break;
        case 3:
            if (st == 0 && D_800F0F42 < 0x17 && obj_in_attacking_half(&D_800F7D28[id], id) == -1) {
                ret = shot;
            }
            break;
        case 5:
            if (D_800F0F42 == 0x17) {
                o = &D_800F7D28[id];
                h = angle_from_attacked_goal(o, id);
                if ((s16)angle_diff(h, o->spin) < 0x31C) {
                    n = ball_low_meeting_frame(o, id);
                    if (n > 0) {
                        ball_forecast_get(n, &pos);
                        if ((s16)angle_diff(h, angle_from_point(o, pos.x, pos.y)) < 0x200) {
                            ret = shot;
                            if (keep == 1) {
                                D_800FC380[side] = n;
                                D_800FC398[side].x = pos.x;
                                D_800FC398[side].y = pos.y;
                                D_800FC398[side].z = pos.z;
                            }
                        }
                    }
                }
            }
            break;
        case 8:
            if (st == 0 && D_800F0F42 < 0x17 && obj_in_attacking_half(&D_800F7D28[id], id) == 0) {
                ret = shot;
            }
            break;
        case 14:
            if (st == 0 && D_800F0F42 < 0x17) {
                o = &D_800F7D28[id];
                point_behind_obj(o, id, 0xC44441, o->spin, &pos);
                if (pos.y > -0x1222000 && pos.y < 0x1222000 && pos.x > -0x1C00000 && pos.x < 0x1C00000) {
                    ret = shot;
                }
            }
            break;
        case 21:
            if (st == -1 && D_800F0F42 < 0x17 && D_800E9780[id] <= 0x300543) {
                ret = shot;
            }
            break;
        case 22:
            if (st == -1 && D_800F0F42 < 0x17 && D_800E9780[id] <= 0x718E3) {
                ret = shot;
            }
            break;
        case 23: case 26: case 28:
            if (st == -1 && D_800F0F42 < 0x17) {
                ret = shot;
            }
            break;
        case 24: case 25:
            if (st == -1) {
                if (player_attack_dir(id) == 0) {
                    if (D_800F9440 <= 0x12147A8) {
                        ret = shot;
                    }
                } else {
                    if (D_800F9440 > -0x12147A9) {
                        ret = shot;
                    }
                }
            }
            break;
        case 31:
            if (D_800FB585 == 1) {
                if (id < 11) {
                    k = 0;
                } else {
                    k = 11;
                }
                if (D_800F0F42 == 0x17) {
                    if (D_800F7D28[k].x > 0) {
                        if (D_800F7D28[23].x < D_800F7D28[k].x && D_800E9780[k] > 0x12321) {
                            ret = shot;
                        }
                    } else {
                        if (D_800F7D28[23].x > D_800F7D28[k].x && D_800E9780[k] > 0x12321) {
                            ret = shot;
                        }
                    }
                } else if (k != D_800F0F42) {
                    ret = shot;
                }
            }
            break;
        case 27:
            if (st == -1 && D_800F0F42 < 0x17 && side != (D_800F0F42 >= 11)) {
                ret = shot;
            }
            break;
        case 30:
            if (st == -1 && D_800F0F42 < 0x17 && ball_in_own_penalty_area(id, 0x222221) == 0) {
                ret = shot;
            }
            break;
        case 7: case 20: case 29: default:
            ret = shot;
            break;
        }
    } else {
        switch (type) {
        case 7: case 20: case 29:
            ret = shot;
            break;
        }
    }
    if (ret != 0x6A) {
        if (D_800D1680[type] << 12 > D_800FC368[side]) {
            ret = 0x6A;
        }
    }
    return ret;
}
